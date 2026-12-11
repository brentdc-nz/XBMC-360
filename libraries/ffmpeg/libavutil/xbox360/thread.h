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

/**
 * @file
 * Xbox 360: where FFmpeg's worker threads run
 */

#ifndef AVUTIL_XBOX360_THREAD_H
#define AVUTIL_XBOX360_THREAD_H

#include <pthread.h>

/**
 * Puts worker n on a hardware thread of its own. A thread on the Xbox 360
 * stays on the hardware thread it started on (its creator's) unless it's
 * moved, so the workers go round hardware threads 1 to 5 (0 is the
 * system's), as av_cpu_count() has them. A frame thread runs at the highest
 * priority, as it did in the FFmpeg 1.2 port (xb_thread.c).
 */
void avpriv_xbox360_thread_processor(pthread_t thread, int n, int highest);

#endif /* AVUTIL_XBOX360_THREAD_H */
