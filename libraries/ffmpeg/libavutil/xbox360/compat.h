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
 * Xbox 360: what FFmpeg's headers need that the XDK's C compiler (C89) lacks
 */

#ifndef AVUTIL_XBOX360_COMPAT_H
#define AVUTIL_XBOX360_COMPAT_H

/**
 * A buffer of 64 bytes for a string that's used straight away, as an
 * argument to av_log(): what av_err2str(), av_fourcc2str(), av_ts2str() and
 * av_ts2timestr() write into here, for the compound literal they use
 * elsewhere. It's one of a ring of 16, so it's good until 15 more are taken.
 */
char *avpriv_xbox360_strbuf(void);

#endif /* AVUTIL_XBOX360_COMPAT_H */
