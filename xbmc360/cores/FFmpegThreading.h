#ifndef FFMPEG_THREADING_H
#define FFMPEG_THREADING_H

// Xbox 360: Initializes the pthreads-win32 static library and FFmpeg's log.
// Must be called once at startup before any FFmpeg or pthreads usage.
void ffmpeg_threading_init(void);

// Xbox 360: Tears down pthreads-win32.
// Must be called once at shutdown after all FFmpeg usage is complete.
void ffmpeg_threading_deinit(void);

// Lets FFmpeg's next so many verbose and debug messages into the log, as notices (a file being opened)
void ffmpeg_log_burst(int lines);

#endif // FFMPEG_THREADING_H
