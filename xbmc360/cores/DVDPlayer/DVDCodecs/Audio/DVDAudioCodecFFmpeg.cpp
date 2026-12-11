#include "Utils\Log.h"
#include "DVDAudioCodecFFmpeg.h"
#include "GUISettings.h"
#include "utils\stdafx.h"
#include <malloc.h>
#include <stdio.h>

// The most one decoded frame can be (1 second of 48 kHz 32-bit audio), as FFmpeg had it before 4.0
#define AVCODEC_MAX_AUDIO_FRAME_SIZE 192000

CDVDAudioCodecFFmpeg::CDVDAudioCodecFFmpeg() : CDVDAudioCodec()
{
	m_iBufferSize2 = 0;
	m_pBuffer2     = (BYTE*)_aligned_malloc(AVCODEC_MAX_AUDIO_FRAME_SIZE + AV_INPUT_BUFFER_PADDING_SIZE, 16);
	memset(m_pBuffer2, 0, AVCODEC_MAX_AUDIO_FRAME_SIZE + AV_INPUT_BUFFER_PADDING_SIZE);

	m_iBuffered = 0;
	m_pCodecContext = NULL;
	m_pConvert = NULL;
	m_bOpenedCodec = false;
	m_pFrame1 = NULL;
	m_iSampleFormat = AV_SAMPLE_FMT_NONE;
	m_eof = false;
}

CDVDAudioCodecFFmpeg::~CDVDAudioCodecFFmpeg()
{
	_aligned_free(m_pBuffer2);
	Dispose();
}

bool CDVDAudioCodecFFmpeg::Open(CDVDStreamInfo &hints, CDVDCodecOptions &options)
{
	AVCodec* pCodec;
	m_bOpenedCodec = false;

	pCodec = avcodec_find_decoder(hints.codec);
	
	if (!pCodec)
	{
		CLog::Log(LOGDEBUG,"CDVDAudioCodecFFmpeg::Open() Unable to find codec %d", hints.codec);
		return false;
	}

	m_pCodecContext = avcodec_alloc_context3(pCodec);
	if (!m_pCodecContext)
		return false;
	m_pCodecContext->debug_mv = 0;
	m_pCodecContext->debug = 0;
	m_pCodecContext->workaround_bugs = 1;

	// Xbox 360: Audio decoders are not frame threaded, so FFmpeg's choice is one thread
	// (av_cpu_count() is still the Xenon's 5 usable hardware threads)
	m_pCodecContext->thread_count = 0;

	if (pCodec->capabilities & AV_CODEC_CAP_TRUNCATED)
		m_pCodecContext->flags |= AV_CODEC_FLAG_TRUNCATED;

	m_pCodecContext->channels = hints.channels;
	m_pCodecContext->sample_rate = hints.samplerate;
	m_pCodecContext->block_align = hints.blockalign;
	m_pCodecContext->bit_rate = hints.bitrate;
	m_pCodecContext->bits_per_coded_sample = hints.bitspersample;

	if(m_pCodecContext->bits_per_coded_sample == 0)
		m_pCodecContext->bits_per_coded_sample = 16;
 
	// If we need to downmix, do it in ffmpeg as codecs are smarter then we can ever be
	if(g_guiSettings.GetBool("audiooutput.downmixmultichannel"))
		m_pCodecContext->request_channel_layout = AV_CH_LAYOUT_STEREO;

	if( hints.extradata && hints.extrasize > 0 )
	{
		m_pCodecContext->extradata = (uint8_t*)av_mallocz(hints.extrasize + AV_INPUT_BUFFER_PADDING_SIZE);
		
		if(m_pCodecContext->extradata)
		{
			m_pCodecContext->extradata_size = hints.extrasize;
			memcpy(m_pCodecContext->extradata, hints.extradata, hints.extrasize);
		}
	}

	m_pCodecContext->request_sample_fmt = AV_SAMPLE_FMT_S16;

	if (avcodec_open2(m_pCodecContext, pCodec, NULL) < 0)
	{
		CLog::Log(LOGDEBUG,"CDVDAudioCodecFFmpeg::Open() Unable to open codec");
		Dispose();
		return false;
	}
  
	m_pFrame1 = av_frame_alloc();

	if (!m_pFrame1)
	{
		Dispose();
		return false;
	}

	m_bOpenedCodec = true;
	m_iSampleFormat = AV_SAMPLE_FMT_NONE;
	m_eof = false;
	
	return true;
}

void CDVDAudioCodecFFmpeg::Dispose()
{
	av_frame_free(&m_pFrame1);
	ClearFrames();

	if (m_pConvert)
		swr_free(&m_pConvert);

	// Closes the codec and frees the extradata too
	avcodec_free_context(&m_pCodecContext);
	m_bOpenedCodec = false;

	m_iBufferSize1 = 0;
	m_iBufferSize2 = 0;
	m_iBuffered = 0;
	m_eof = false;
}

void CDVDAudioCodecFFmpeg::ClearFrames()
{
	for (std::vector<AVFrame*>::iterator it = m_frames.begin(); it != m_frames.end(); ++it)
		av_frame_free(&*it);
		
	m_frames.clear();
}

int CDVDAudioCodecFFmpeg::Decode(BYTE* pData, int iSize)
{
	if (!m_pCodecContext) return -1;

	m_iBufferSize1 = 0;
	m_iBufferSize2 = 0;

	// FFmpeg 4 takes a whole packet at a time, and one packet can decode to several
	// frames. The packet is given to the decoder once and reported used in full, as the
	// decoder does; every frame it yields is kept and handed out one per call, so that
	// DVDPlayerAudio, which returns on the first frame it gets, still gets them all.
	
	if (pData && iSize > 0 && !m_eof)
	{
		AVPacket avpkt;
		av_init_packet(&avpkt);
		avpkt.data = pData;
		avpkt.size = iSize;

		int ret = avcodec_send_packet(m_pCodecContext, &avpkt);
		// EAGAIN: the decoder still holds a packet, which is not the case once what it
		// has is taken below; anything else is a failure of the packet
		if (ret < 0 && ret != AVERROR(EAGAIN))
			return ret;

		for (;;)
		{
			AVFrame* frame = av_frame_alloc();
			if (!frame)
				break;
			ret = avcodec_receive_frame(m_pCodecContext, frame);
			if (ret < 0)
			{
				av_frame_free(&frame);
				if (ret == AVERROR_EOF)
					m_eof = true;
				break;
			}
			m_frames.push_back(frame);
		}
	}

	// Bytes the decoder has taken that are not a frame yet, as 1.2's Decode kept: only
	// meaningful for the dts DVDPlayerAudio works out from what is left undecoded
	m_iBuffered = m_frames.empty() ? iSize : 0;

	if (m_frames.empty())
		return iSize;

	// This call's frame: the next Decode call releases it, as 1.2's did
	av_frame_unref(m_pFrame1);
	av_frame_move_ref(m_pFrame1, m_frames.front());
	av_frame_free(&m_frames.front());
	m_frames.erase(m_frames.begin());
	AVFrame* frame = m_pFrame1;
	m_iBufferSize1 = av_samples_get_buffer_size(NULL, m_pCodecContext->channels, frame->nb_samples, m_pCodecContext->sample_fmt, 1);

	if(m_pCodecContext->sample_fmt != AV_SAMPLE_FMT_S16 && m_iBufferSize1 > 0)
	{
		if(m_pConvert && m_pCodecContext->sample_fmt != m_iSampleFormat)
			swr_free(&m_pConvert);

		if(!m_pConvert)
		{
			m_iSampleFormat = m_pCodecContext->sample_fmt;
			m_pConvert = swr_alloc_set_opts(NULL,
						av_get_default_channel_layout(m_pCodecContext->channels), AV_SAMPLE_FMT_S16, m_pCodecContext->sample_rate,
						av_get_default_channel_layout(m_pCodecContext->channels), m_pCodecContext->sample_fmt, m_pCodecContext->sample_rate,
						0, NULL);
			
			if(!m_pConvert || swr_init(m_pConvert) < 0)
			{
				CLog::Log(LOGERROR, "CDVDAudioCodecFFmpeg::Decode - Unable to convert %d to AV_SAMPLE_FMT_S16", m_pCodecContext->sample_fmt);
				m_iBufferSize1 = 0;
				m_iBufferSize2 = 0;
				return iSize;
			}
		}

		int len = m_iBufferSize1 / av_get_bytes_per_sample(m_pCodecContext->sample_fmt);
		
		if(swr_convert(m_pConvert, &m_pBuffer2, len, (const uint8_t**)frame->data, frame->nb_samples) < 0)
		{
			CLog::Log(LOGERROR, "CDVDAudioCodecFFmpeg::Decode - Unable to convert %d to AV_SAMPLE_FMT_S16", (int)m_pCodecContext->sample_fmt);
			m_iBufferSize1 = 0;
			m_iBufferSize2 = 0;
			return iSize;
		}

		m_iBufferSize1 = 0;
		m_iBufferSize2 = len * av_get_bytes_per_sample(AV_SAMPLE_FMT_S16);
	}

	return iSize;
}

int CDVDAudioCodecFFmpeg::GetData(BYTE** dst)
{
	if(m_iBufferSize2)
	{
		*dst = m_pBuffer2;
		return m_iBufferSize2;
	}

	if(m_iBufferSize1)
	{
		*dst = m_pFrame1->data[0];
		return m_iBufferSize1;
	}
	
	return 0;
}

void CDVDAudioCodecFFmpeg::Reset()
{
	if(m_pCodecContext) avcodec_flush_buffers(m_pCodecContext);
	ClearFrames();
	if(m_pFrame1) av_frame_unref(m_pFrame1);
	m_iBufferSize1 = 0;
	m_iBufferSize2 = 0;
	m_iBuffered = 0;
	m_eof = false;
}

int CDVDAudioCodecFFmpeg::GetChannels()
{
	if(m_pCodecContext) return m_pCodecContext->channels;
	return 0;
}

int CDVDAudioCodecFFmpeg::GetSampleRate()
{
	if(m_pCodecContext) return m_pCodecContext->sample_rate;
	return 0;
}

int CDVDAudioCodecFFmpeg::GetBitsPerSample()
{
	return 16;
}

int CDVDAudioCodecFFmpeg::GetBitRate()
{
	if (m_pCodecContext)
		return m_pCodecContext->bit_rate;
		
	return 0;
}