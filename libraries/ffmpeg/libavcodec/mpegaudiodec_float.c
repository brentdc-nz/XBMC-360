/*
 * Float MPEG Audio decoder
 * Copyright (c) 2010 Michael Niedermayer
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

#include "config.h"
#include "libavutil/samplefmt.h"

#define USE_FLOATS 1

#include "mpegaudio.h"

#define SHR(a,b)       ((a)*(1.0f/(1<<(b))))
#define FIXR_OLD(a)    ((int)((a) * FRAC_ONE + 0.5))
#define FIXR(x)        ((float)(x))
#define FIXHR(x)       ((float)(x))
#define MULH3(x, y, s) ((s)*(y)*(x))
#define MULLx(x, y, s) ((y)*(x))
#define RENAME(a) a ## _float
#define OUT_FMT   AV_SAMPLE_FMT_FLT
#define OUT_FMT_P AV_SAMPLE_FMT_FLTP

#include "mpegaudiodec_template.c"

#if CONFIG_MP1FLOAT_DECODER
static const enum AVSampleFormat tmp__0[] = { AV_SAMPLE_FMT_FLTP,
                                                      AV_SAMPLE_FMT_FLT,
                                                      AV_SAMPLE_FMT_NONE };
AVCodec ff_mp1float_decoder = {
    "mp1float",
    NULL_IF_CONFIG_SMALL("MP1 (MPEG audio layer 1)"),
    AVMEDIA_TYPE_AUDIO,
    AV_CODEC_ID_MP1,
    AV_CODEC_CAP_DR1,
    0, 0, 0, tmp__0,
    0, 0, 0, 0, 0, sizeof(MPADecodeContext),
    0, 0, 0, 0, 0, decode_init,
    0, 0, decode_frame,
    decode_close,
    0, 0, 0, flush,

};
#endif
#if CONFIG_MP2FLOAT_DECODER
static const enum AVSampleFormat tmp__1[] = { AV_SAMPLE_FMT_FLTP,
                                                      AV_SAMPLE_FMT_FLT,
                                                      AV_SAMPLE_FMT_NONE };
AVCodec ff_mp2float_decoder = {
    "mp2float",
    NULL_IF_CONFIG_SMALL("MP2 (MPEG audio layer 2)"),
    AVMEDIA_TYPE_AUDIO,
    AV_CODEC_ID_MP2,
    AV_CODEC_CAP_DR1,
    0, 0, 0, tmp__1,
    0, 0, 0, 0, 0, sizeof(MPADecodeContext),
    0, 0, 0, 0, 0, decode_init,
    0, 0, decode_frame,
    decode_close,
    0, 0, 0, flush,

};
#endif
#if CONFIG_MP3FLOAT_DECODER
static const enum AVSampleFormat tmp__2[] = { AV_SAMPLE_FMT_FLTP,
                                                      AV_SAMPLE_FMT_FLT,
                                                      AV_SAMPLE_FMT_NONE };
AVCodec ff_mp3float_decoder = {
    "mp3float",
    NULL_IF_CONFIG_SMALL("MP3 (MPEG audio layer 3)"),
    AVMEDIA_TYPE_AUDIO,
    AV_CODEC_ID_MP3,
    AV_CODEC_CAP_DR1,
    0, 0, 0, tmp__2,
    0, 0, 0, 0, 0, sizeof(MPADecodeContext),
    0, 0, 0, 0, 0, decode_init,
    0, 0, decode_frame,
    decode_close,
    0, 0, 0, flush,

};
#endif
#if CONFIG_MP3ADUFLOAT_DECODER
static const enum AVSampleFormat tmp__3[] = { AV_SAMPLE_FMT_FLTP,
                                                      AV_SAMPLE_FMT_FLT,
                                                      AV_SAMPLE_FMT_NONE };
AVCodec ff_mp3adufloat_decoder = {
    "mp3adufloat",
    NULL_IF_CONFIG_SMALL("ADU (Application Data Unit) MP3 (MPEG audio layer 3)"),
    AVMEDIA_TYPE_AUDIO,
    AV_CODEC_ID_MP3ADU,
    AV_CODEC_CAP_DR1,
    0, 0, 0, tmp__3,
    0, 0, 0, 0, 0, sizeof(MPADecodeContext),
    0, 0, 0, 0, 0, decode_init,
    0, 0, decode_frame_adu,
    decode_close,
    0, 0, 0, flush,

};
#endif
#if CONFIG_MP3ON4FLOAT_DECODER
static const enum AVSampleFormat tmp__4[] = { AV_SAMPLE_FMT_FLTP,
                                                      AV_SAMPLE_FMT_NONE };
AVCodec ff_mp3on4float_decoder = {
    "mp3on4float",
    NULL_IF_CONFIG_SMALL("MP3onMP4"),
    AVMEDIA_TYPE_AUDIO,
    AV_CODEC_ID_MP3ON4,
    AV_CODEC_CAP_DR1,
    0, 0, 0, tmp__4,
    0, 0, 0, 0, 0, sizeof(MP3On4DecodeContext),
    0, 0, 0, 0, 0, decode_init_mp3on4,
    0, 0, decode_frame_mp3on4,
    decode_close_mp3on4,
    0, 0, 0, flush_mp3on4,

};
#endif
