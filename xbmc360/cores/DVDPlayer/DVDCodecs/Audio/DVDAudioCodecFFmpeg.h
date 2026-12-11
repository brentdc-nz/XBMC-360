#ifndef H_CDVDAUDIOCODECFFMPEG
#define H_CDVDAUDIOCODECFFMPEG

#include "DVDAudioCodec.h"

#include <vector>

extern "C"
{
#include "libswresample/swresample.h"
}

class CDVDAudioCodecFFmpeg : public CDVDAudioCodec
{
public:
	CDVDAudioCodecFFmpeg();
	virtual ~CDVDAudioCodecFFmpeg();

	virtual bool Open(CDVDStreamInfo &hints, CDVDCodecOptions &options);
	virtual void Dispose();
	virtual int Decode(BYTE* pData, int iSize);
	virtual int GetData(BYTE** dst);
	virtual void Reset();
	virtual int GetChannels();
	virtual int GetSampleRate();
	virtual int GetBitsPerSample();
	virtual const char* GetName() { return "FFmpeg"; }
	virtual int GetBufferSize() { return m_iBuffered; }
	virtual int GetBitRate();

protected:
	void ClearFrames();

	AVCodecContext* m_pCodecContext;
	SwrContext*     m_pConvert;
	enum AVSampleFormat m_iSampleFormat;

	AVFrame* m_pFrame1;
	int   m_iBufferSize1;

	// Frames decoded from the packets, handed out one per Decode call (FFmpeg 4 takes a
	// whole packet at a time, and one packet can decode to several frames)
	std::vector<AVFrame*> m_frames;
	// FFmpeg 4: the decoder has returned AVERROR_EOF and gives no more until flushed
	bool  m_eof;

	BYTE *m_pBuffer2;
	int   m_iBufferSize2;

	bool m_bOpenedCodec;
	int m_iBuffered;

#if 0//ndef _HARDLINKED
	DllAvCodec m_dllAvCodec;
	DllAvUtil m_dllAvUtil;
	DllSwResample m_dllSwResample;
#endif
};

#endif //H_CDVDAUDIOCODECFFMPEG