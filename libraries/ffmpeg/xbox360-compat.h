/*
 * Forced into every FFmpeg source for the Xbox 360 XDK (VS2010's C compiler), as FFmpeg's configure does for MSVC
 * before 2013 (configure: msvcrt): C99 snprintf and strtod from compat/, and inline as __inline (the project
 * defines inline=__inline). The sources themselves were converted with c99-to-c89.
 */
#ifndef FFMPEG_XBOX360_COMPAT_H
#define FFMPEG_XBOX360_COMPAT_H

#include "compat/msvcrt/snprintf.h"

#define strtod avpriv_strtod

/* VS2010's CRT has these as _strtoi64 and _strtoui64 */
#define strtoll  _strtoi64
#define strtoull _strtoui64

/* The XDK's getenv() crashes (RIP): there's no environment, so nothing is set. After stdlib.h declares it, so that
   declaration isn't changed. */
#include <stdlib.h>
#undef getenv
#define getenv(name) ((char *) NULL)

#endif /* FFMPEG_XBOX360_COMPAT_H */
