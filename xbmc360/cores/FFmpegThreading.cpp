#include "utils\stdafx.h"
#include "utils\Log.h"
#include "cores\FFmpegThreading.h"

#define PTW32_STATIC_LIB
#include <pthread.h>

extern "C" {
#include "libavutil\log.h"
}

// FFmpeg's debug messages let through as notices, the first so many after each file is opened (ffmpeg_log_burst):
// enough to say how far opening one got, without a line for every frame after
static volatile long s_debugBurst = 0;

void ffmpeg_log_burst(int lines)
{
	InterlockedExchange(&s_debugBurst, lines);
}

// FFmpeg's own messages, into our log: its errors and warnings as ours, what it reports
// (AV_LOG_INFO) as notices, its verbose and debug ones as notices during a burst. A playback
// that stops partway then says what FFmpeg last said
static void ffmpeg_log_cb(void* ptr, int level, const char* fmt, va_list vl)
{
	if (level > av_log_get_level())
		return;
	if (level > AV_LOG_INFO && InterlockedDecrement(&s_debugBurst) < 0)
	{
		s_debugBurst = 0;
		return;
	}

	char line[1024];
	int printPrefix = 1;
	av_log_format_line(ptr, level, fmt, vl, line, sizeof(line), &printPrefix);

	size_t len = strlen(line);
	while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r'))
		line[--len] = 0;
	if (!len)
		return;

	int ourLevel = level <= AV_LOG_ERROR ? LOGERROR : level <= AV_LOG_WARNING ? LOGWARNING : LOGNOTICE;
	CLog::Log(ourLevel, "ffmpeg: %s", line);
}

// pthreads-win32 internal init/term for static lib builds (see README.Xbox)
extern "C" int ptw32_processInitialize(void);
extern "C" void ptw32_processTerminate(void);

// pthreads-win32 function pointer that must be set manually for static builds.
// pthread_win32_process_attach_np (which normally sets this) is compiled out
// by PTW32_STATIC_LIB. Without it, any pthreads function using
// PTW32_INTERLOCKED_COMPARE_EXCHANGE (e.g. pthread_mutex_destroy) crashes
// by calling through a NULL function pointer.
extern "C" long (WINAPI * ptw32_interlocked_compare_exchange)(long*, long, long);

// Wrapper needed because InterlockedCompareExchange is a compiler intrinsic
// on Xbox 360 (PowerPC) — you can't take its address directly.
static long WINAPI xbox360_InterlockedCompareExchange(long *dest, long exchange, long comparand)
{
	return InterlockedCompareExchange(dest, exchange, comparand);
}

// FFmpeg 4 locks its codecs with pthreads itself: the lock manager 1.2 had (av_lockmgr_register)
// is gone from it, and FFmpeg's own messages go to the log here
void ffmpeg_threading_init(void)
{
	ptw32_processInitialize();
	ptw32_interlocked_compare_exchange = xbox360_InterlockedCompareExchange;

	// Debug, so the bursts can be had: outside one, the callback drops them before formatting
	av_log_set_level(AV_LOG_DEBUG);
	av_log_set_callback(ffmpeg_log_cb);
}

void ffmpeg_threading_deinit(void)
{
	ptw32_processTerminate();
}
