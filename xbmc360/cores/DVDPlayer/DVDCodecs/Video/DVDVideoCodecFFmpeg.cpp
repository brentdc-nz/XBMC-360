#include "utils\Log.h"
#include "DVDVideoCodecFFmpeg.h"
#include "..\..\DVDDemuxers\DVDDemux.h"
#include "..\..\DVDStreamInfo.h"
#include "..\..\DVDClock.h"
#include "..\..\DVDCodecs/DVDCodecs.h"
#include "AdvancedSettings.h"

extern "C" 
{
#include "libswscale\swscale.h"
#include "libavutil\opt.h"
#include "libavutil\imgutils.h"
}

#define RINT(x) ((x) >= 0 ? ((int)((x) + 0.5)) : ((int)((x) - 0.5)))

// AVFrame.qscale_type's values, which FFmpeg 4.0 keeps in libavcodec/internal.h
#define FF_QSCALE_TYPE_MPEG1 0
#define FF_QSCALE_TYPE_MPEG2 1
#define FF_QSCALE_TYPE_H264  2

CDVDVideoCodecFFmpeg::CDVDVideoCodecFFmpeg() : CDVDVideoCodec()
{
	m_pCodecContext = NULL;
	m_pConvertFrame = NULL;
	m_pFrame = NULL;
	m_pFrameNext = NULL;
	m_hasFrameNext = false;
	m_eof = false;

	m_iPictureWidth = 0;
	m_iPictureHeight = 0;

	m_iScreenWidth = 0;
	m_iScreenHeight = 0;
	m_dts = DVD_NOPTS_VALUE;
}

CDVDVideoCodecFFmpeg::~CDVDVideoCodecFFmpeg()
{
	Dispose();
}

bool CDVDVideoCodecFFmpeg::Open(CDVDStreamInfo &hints, CDVDCodecOptions &options)
{
	AVCodec* pCodec;

//	if (!m_dllAvUtil.Load() || !m_dllAvCodec.Load()) return false;

	pCodec = avcodec_find_decoder(hints.codec);

	if(pCodec == NULL)
	{
		CLog::Log(LOGDEBUG,"CDVDVideoCodecFFmpeg::Open() Unable to find codec %d", hints.codec);
		    return false;
	}

	CLog::Log(LOGNOTICE,"CDVDVideoCodecFFmpeg::Open() Using codec: %s",pCodec->long_name ? pCodec->long_name : pCodec->name);

	m_pCodecContext = avcodec_alloc_context3(pCodec);

	if (!m_pCodecContext)
		return false;

	m_pCodecContext->opaque = (void*)this;
	m_pCodecContext->debug_mv = 0;
	m_pCodecContext->debug = 0;
	m_pCodecContext->workaround_bugs = FF_BUG_AUTODETECT;
	m_pCodecContext->codec_tag = hints.codec_tag;

	// Xbox 360: multi-threaded decoding over the Xenon's hardware threads.
	// thread_count 0 lets FFmpeg choose: av_cpu_count() gives the 5 threads after
	// thread 0 (the system's), and the workers are pinned to them (libavutil/xbox360/thread.h)
	m_pCodecContext->thread_count = 0;

	//Allow non spec compliant speedup tricks
	//if (g_guiSettings.GetBool("videoplayer.fast")) // TODO: Port settings from xbmc4xbox
	//	m_pCodecContext->flags2 |= AV_CODEC_FLAG2_FAST;

	// If we don't do this, then some codecs seem to fail.
	m_pCodecContext->coded_height = hints.height;
	m_pCodecContext->coded_width = hints.width;
	m_pCodecContext->bits_per_coded_sample = hints.bitsperpixel;

	if( hints.extradata && hints.extrasize > 0 )
	{
		m_pCodecContext->extradata_size = hints.extrasize;
		m_pCodecContext->extradata = (uint8_t*)av_mallocz(hints.extrasize + AV_INPUT_BUFFER_PADDING_SIZE);
		memcpy(m_pCodecContext->extradata, hints.extradata, hints.extrasize);
	}

	AVDiscard discardVals[] = {AVDISCARD_DEFAULT, AVDISCARD_NONREF, AVDISCARD_BIDIR, AVDISCARD_NONKEY, AVDISCARD_ALL};
	//AVDiscard avDiscard = discardVals[g_guiSettings.GetInt("videoplayer.skiploopfilter")]; // TODO: Port settings from xbmc4xbox
	AVDiscard avDiscard = AVDISCARD_DEFAULT;

	if (avDiscard != AVDISCARD_DEFAULT)
		m_pCodecContext->skip_loop_filter = avDiscard;

	// Set any special options
	for(std::vector<CDVDCodecOption>::iterator it = options.m_keys.begin(); it != options.m_keys.end(); it++)
	{
		av_opt_set(m_pCodecContext, it->m_name.c_str(), it->m_value.c_str(), 0);
	}

	if(avcodec_open2(m_pCodecContext, pCodec, NULL) < 0)
	{
		CLog::Log(LOGDEBUG,"CDVDVideoCodecFFmpeg::Open() Unable to open codec");
		avcodec_free_context(&m_pCodecContext);
		return false;
	}

	m_pFrame = av_frame_alloc();

	if(!m_pFrame)
	{
		avcodec_free_context(&m_pCodecContext);
		return false;
	}

	m_pFrameNext = av_frame_alloc();
	
	if(!m_pFrameNext)
	{
		av_frame_free(&m_pFrame);
		avcodec_free_context(&m_pCodecContext);
		return false;
	}
	
	m_hasFrameNext = false;

	CLog::Log(LOGNOTICE,"CDVDVideoCodecFFmpeg::Open() threads: %d, frame threading: %s",
		m_pCodecContext->thread_count, (pCodec->capabilities & AV_CODEC_CAP_FRAME_THREADS) ? "yes" : "no");

	if(pCodec->name)
		m_name = CStdString("ff-") + pCodec->name;
	else
		m_name = "ffmpeg";

	return true;
}

void CDVDVideoCodecFFmpeg::FreeConvertFrame()
{
	if (!m_pConvertFrame)
		return;

	// the planes are one buffer, as av_image_alloc made them
	av_freep(&m_pConvertFrame->data[0]);
	av_frame_free(&m_pConvertFrame);
}

void CDVDVideoCodecFFmpeg::Dispose()
{
	av_frame_free(&m_pFrame);
	av_frame_free(&m_pFrameNext);
	m_hasFrameNext = false;

	FreeConvertFrame();

	// closes the codec and frees the extradata too
	avcodec_free_context(&m_pCodecContext);
	m_eof = false;

#if 0//ndef _HARDLINKED
	m_dllAvCodec.Unload();
	m_dllAvUtil.Unload();
#endif
}

void CDVDVideoCodecFFmpeg::SetDropState(bool bDrop)
{
	if( m_pCodecContext )
	{
		if( bDrop )
		{
			m_pCodecContext->skip_frame = AVDISCARD_NONREF;
			m_pCodecContext->skip_idct = AVDISCARD_NONREF;
		}
		else
		{
			m_pCodecContext->skip_frame = AVDISCARD_DEFAULT;
			m_pCodecContext->skip_idct = AVDISCARD_DEFAULT;
		}
	}
}

union pts_union
{
	double  pts_d;
	int64_t pts_i;
};

static int64_t pts_dtoi(double pts)
{
	pts_union u;
	u.pts_d = pts;
	return u.pts_i;
}

static double pts_itod(int64_t pts)
{
	pts_union u;
	u.pts_i = pts;
	return u.pts_d;
}

int CDVDVideoCodecFFmpeg::Decode(BYTE* pData, int iSize, double dts, double pts)
{
	if(!m_pCodecContext)
		return VC_ERROR;

	m_dts = dts;
	m_pCodecContext->reordered_opaque = pts_dtoi(pts);

	// A packet is given only when DVDPlayerVideo passes one: a drain call comes as a NULL
	// pointer (Kodi's AddData does the same). A NULL or empty packet must not reach
	// avcodec_send_packet: in FFmpeg 4 that is the end of the stream, after which the
	// decoder gives no more until it is flushed.
	if (!m_eof && pData && iSize > 0)
	{
		AVPacket avpkt;
		av_init_packet(&avpkt);
		avpkt.data = pData;
		avpkt.size = iSize;
		/* We lie, but this flag is only used by pngdec.c.
		 * Setting it correctly would allow CorePNG decoding. */
		avpkt.flags = AV_PKT_FLAG_KEY;

		int ret = avcodec_send_packet(m_pCodecContext, &avpkt);
		
		// EAGAIN: the decoder still holds the packet given before, which is consumed below
		if (ret < 0 && ret != AVERROR(EAGAIN))
		{
			CLog::Log(LOGERROR, "%s - avcodec_send_packet returned failure (%d)", __FUNCTION__, ret);
			return VC_ERROR;
		}
	}

	av_frame_unref(m_pFrame);
	int ret;
	
	if (m_hasFrameNext)
	{
		// the picture taken ahead by the call before is this call's
		av_frame_move_ref(m_pFrame, m_pFrameNext);
		m_hasFrameNext = false;
		ret = 0;
	}
	else
		ret = avcodec_receive_frame(m_pCodecContext, m_pFrame);
		
	if (ret == AVERROR_EOF)
	{
		// The decoder is drained: nothing more until it is flushed or reopened
		m_eof = true;
		return VC_BUFFER;
	}
	
	// EAGAIN: a frame is wanted, but the decoder needs another packet first
	if (ret == AVERROR(EAGAIN))
		return VC_BUFFER;
		
	if (ret < 0)
	{
		CLog::Log(LOGERROR, "%s - avcodec_receive_frame returned failure (%d)", __FUNCTION__, ret);
		return VC_ERROR;
	}

	if(m_pCodecContext->pix_fmt != AV_PIX_FMT_YUV420P
	&& m_pCodecContext->pix_fmt != AV_PIX_FMT_YUVJ420P)
	{
#if 0//ndef _HARDLINKED
		if(!m_dllSwScale.IsLoaded())
		{
			if(!m_dllSwScale.Load())
				return VC_ERROR;
		}
#endif
		if(!m_pConvertFrame)
		{
			m_pConvertFrame = av_frame_alloc();
			if (!m_pConvertFrame)
				return VC_ERROR;

			// Due to a bug in swscale we need to allocate one extra line of data.
			// Aligned to 1, as the planes are laid out for the renderer as they were
			// in FFmpeg 1.2 (its avpicture_alloc was this call with 1)
			if(av_image_alloc(&m_pConvertFrame->data[0]
							, &m_pConvertFrame->linesize[0]
							, m_pCodecContext->width
							, m_pCodecContext->height+1
							, AV_PIX_FMT_YUV420P, 1) < 0)
			{
				FreeConvertFrame();
				return VC_ERROR;
			}
		}

		// Convert the picture
		struct SwsContext *context = sws_getContext(m_pCodecContext->width, m_pCodecContext->height,
                                         m_pCodecContext->pix_fmt, m_pCodecContext->width, m_pCodecContext->height,
                                         AV_PIX_FMT_YUV420P, SWS_FAST_BILINEAR, NULL, NULL, NULL);

    	if(context == NULL)
    	{
      		CLog::Log(LOGERROR, "CDVDVideoCodecFFmpeg::Decode - unable to obtain sws context for w:%i, h:%i, pixfmt: %i", m_pCodecContext->width, m_pCodecContext->height, m_pCodecContext->pix_fmt);
      		return VC_ERROR;
    	}

		sws_scale(context
                          , m_pFrame->data
                          , m_pFrame->linesize
                          , 0
                          , m_pCodecContext->height
                          , m_pConvertFrame->data
                          , m_pConvertFrame->linesize);

		sws_freeContext(context);
	}
	else
	{
		// No need to convert, just free any existing convert buffers
		FreeConvertFrame();
	}

	// VC_BUFFER says the decoder wants another packet. With frame threading it may have
	// more than one picture ready: one call then returns VC_PICTURE alone, and DVDPlayerVideo
	// asks for the rest with a packet-less call. A picture is taken from the decoder ahead
	// to know, and kept for that call.
	av_frame_unref(m_pFrameNext);
	int next = avcodec_receive_frame(m_pCodecContext, m_pFrameNext);
	if (next == AVERROR(EAGAIN))
		m_hasFrameNext = false;
	else if (next < 0 && next != AVERROR_EOF)
		m_hasFrameNext = false;
	else
		m_hasFrameNext = true;

	return VC_PICTURE | (m_hasFrameNext ? 0 : VC_BUFFER);
}

void CDVDVideoCodecFFmpeg::Reset()
{
	av_frame_unref(m_pFrameNext);
	m_hasFrameNext = false;

	avcodec_flush_buffers(m_pCodecContext);
	m_eof = false;

	FreeConvertFrame();
}

bool CDVDVideoCodecFFmpeg::GetPictureCommon(DVDVideoPicture* pDvdVideoPicture)
{
	GetVideoAspect(m_pCodecContext, pDvdVideoPicture->iDisplayWidth, pDvdVideoPicture->iDisplayHeight);

	if(m_pCodecContext->coded_width  && m_pCodecContext->coded_width  < m_pCodecContext->width
                                   && m_pCodecContext->coded_width  > m_pCodecContext->width  - 10)
		pDvdVideoPicture->iWidth = m_pCodecContext->coded_width;
	else
		pDvdVideoPicture->iWidth = m_pCodecContext->width;

	if(m_pCodecContext->coded_height && m_pCodecContext->coded_height < m_pCodecContext->height
                                   && m_pCodecContext->coded_height > m_pCodecContext->height - 10)
		pDvdVideoPicture->iHeight = m_pCodecContext->coded_height;
	else
		pDvdVideoPicture->iHeight = m_pCodecContext->height;

	pDvdVideoPicture->pts = DVD_NOPTS_VALUE;

	if(!m_pFrame)
		return false;

	pDvdVideoPicture->iRepeatPicture = 0.5 * m_pFrame->repeat_pict;
	pDvdVideoPicture->iFlags = DVP_FLAG_ALLOCATED;
	pDvdVideoPicture->iFlags |= m_pFrame->interlaced_frame ? DVP_FLAG_INTERLACED : 0;
	pDvdVideoPicture->iFlags |= m_pFrame->top_field_first ? DVP_FLAG_TOP_FIELD_FIRST: 0;

	if(m_pCodecContext->pix_fmt == AV_PIX_FMT_YUVJ420P)
		pDvdVideoPicture->color_range = 1;

	// FFmpeg 4: the quantizer table is the frame's QP table data, which this gives with
	// its stride and type (FF_QSCALE_TYPE_*: 0 MPEG-1, 1 MPEG-2, 2 H.264). It is the way
	// FFmpeg 4 says to read it, deprecated though it is: the one that is not comes with
	// FFmpeg 5 (AVQPTable). Kodi 18 reads it this way too
	int qscaleType = FF_QSCALE_TYPE_MPEG1;
#pragma warning(push)
#pragma warning(disable: 4996)
	pDvdVideoPicture->qscale_table = av_frame_get_qp_table(m_pFrame, &pDvdVideoPicture->qscale_stride, &qscaleType);
#pragma warning(pop)

	switch(qscaleType)
	{
		case FF_QSCALE_TYPE_MPEG1:
		pDvdVideoPicture->qscale_type = DVP_QSCALE_MPEG1;
		break;

		case FF_QSCALE_TYPE_MPEG2:
		pDvdVideoPicture->qscale_type = DVP_QSCALE_MPEG2;
		break;

		case FF_QSCALE_TYPE_H264:
		pDvdVideoPicture->qscale_type = DVP_QSCALE_H264;
		break;

		default:
		pDvdVideoPicture->qscale_type = DVP_QSCALE_UNKNOWN;
	}

	pDvdVideoPicture->dts = m_dts;
	m_dts = DVD_NOPTS_VALUE;

	if(m_pFrame->reordered_opaque)
		pDvdVideoPicture->pts = pts_itod(m_pFrame->reordered_opaque);
	else
		pDvdVideoPicture->pts = DVD_NOPTS_VALUE;

	return true;
}

bool CDVDVideoCodecFFmpeg::GetPicture(DVDVideoPicture* pDvdVideoPicture)
{
	if(!GetPictureCommon(pDvdVideoPicture))
		return false;

	if(m_pConvertFrame)
	{
		for (int i = 0; i < 4; i++)
			pDvdVideoPicture->data[i]      = m_pConvertFrame->data[i];
		for (int i = 0; i < 4; i++)
			pDvdVideoPicture->iLineSize[i] = m_pConvertFrame->linesize[i];
	}
	else
	{
		for (int i = 0; i < 4; i++)
			pDvdVideoPicture->data[i]      = m_pFrame->data[i];
		for (int i = 0; i < 4; i++)
			pDvdVideoPicture->iLineSize[i] = m_pFrame->linesize[i];
	}

	pDvdVideoPicture->iFlags |= pDvdVideoPicture->data[0] ? 0 : DVP_FLAG_DROPPED;
	pDvdVideoPicture->format = DVDVideoPicture::FMT_YUV420P;

	return true;
}

/*
 * Calculate the height and width this video should be displayed in
 */
void CDVDVideoCodecFFmpeg::GetVideoAspect(AVCodecContext* pCodecContext, unsigned int& iWidth, unsigned int& iHeight)
{
	double aspect_ratio;

	// XXX: use variable in the frame
	if(pCodecContext->sample_aspect_ratio.num == 0)
		aspect_ratio = 0;
	else
		aspect_ratio = av_q2d(pCodecContext->sample_aspect_ratio) * pCodecContext->width / pCodecContext->height;

	if(aspect_ratio <= 0.0) aspect_ratio = (float)pCodecContext->width / (float)pCodecContext->height;

	// XXX: We suppose the screen has a 1.0 pixel ratio - CDVDVideo will compensate it
	iHeight = pCodecContext->height;
	iWidth = ((int)RINT(pCodecContext->height * aspect_ratio)) & -3;
	
	if(iWidth > (unsigned int)pCodecContext->width)
	{
		iWidth = pCodecContext->width;
		iHeight = ((int)RINT(pCodecContext->width / aspect_ratio)) & -3;
	}
}