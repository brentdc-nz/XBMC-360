/*
 * Xbox 360 VideoDSP functions: prefetch with dcbt
 *
 * From the FFmpeg 1.2 Xbox 360 port, for 4.0's VideoDSPContext (the
 * stride a ptrdiff_t).
 *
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

#include "config.h"
#include "libavutil/attributes.h"
#include "libavcodec/videodsp.h"

static void prefetch_xbox360(uint8_t *mem, ptrdiff_t stride, int h)
{
    register const uint8_t *p = mem;
    do {
        __dcbt(0, p);
        p += stride;
    } while (--h);
}

av_cold void ff_videodsp_init_xbox360(VideoDSPContext *ctx, int bpc)
{
    ctx->prefetch = prefetch_xbox360;
}
