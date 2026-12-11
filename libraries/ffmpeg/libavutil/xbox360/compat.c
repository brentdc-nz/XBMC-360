/*
 * This file is part of FFmpeg.
 *
 * FFmpeg is free software; you can redistribute it and/or
 * modify it under the terms of the GNU Lesser General Public
 * License as published by the Free Software Foundation; either
 * version 2.1 of the License, or (at your option) any later version.
 *
 * FFmpeg is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the GNU
 * Lesser General Public License for more details.
 *
 * You should have received a copy of the GNU Lesser General Public
 * License along with FFmpeg; if not, write to the Free Software
 * Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA
 */

#include <xtl.h>

#include "libavutil/avutil.h"
#include "libavutil/error.h"
#include "libavutil/timestamp.h"
#include "compat.h"
#include "thread.h"

#define STRBUF_COUNT 16
#define STRBUF_SIZE  64

/* each string the macros make fits */
typedef char strbuf_fits_error[STRBUF_SIZE >= AV_ERROR_MAX_STRING_SIZE ? 1 : -1];
typedef char strbuf_fits_fourcc[STRBUF_SIZE >= AV_FOURCC_MAX_STRING_SIZE ? 1 : -1];
typedef char strbuf_fits_ts[STRBUF_SIZE >= AV_TS_MAX_STRING_SIZE ? 1 : -1];

static char strbufs[STRBUF_COUNT][STRBUF_SIZE];
static volatile LONG strbuf_next;

char *avpriv_xbox360_strbuf(void)
{
    char *buf = strbufs[(unsigned long) InterlockedIncrement(&strbuf_next) % STRBUF_COUNT];

    buf[0] = 0;
    return buf;
}

void avpriv_xbox360_thread_processor(pthread_t thread, int n, int highest)
{
    HANDLE h = pthread_getw32threadhandle_np(thread);

    SuspendThread(h);
    XSetThreadProcessor(h, 1 + n % 5);
    if (highest)
        SetThreadPriority(h, THREAD_PRIORITY_HIGHEST);
    ResumeThread(h);
}
