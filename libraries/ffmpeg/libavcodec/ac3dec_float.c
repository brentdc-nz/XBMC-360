/*
 * AC-3 Audio Decoder
 * This code was developed as part of Google Summer of Code 2006.
 * E-AC-3 support was added as part of Google Summer of Code 2007.
 *
 * Copyright (c) 2006 Kartikey Mahendra BHATT (bhattkm at gmail dot com)
 * Copyright (c) 2007-2008 Bartlomiej Wolowiec <bartek.wolowiec@gmail.com>
 * Copyright (c) 2007 Justin Ruggles <justin.ruggles@gmail.com>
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

/**
 * Upmix delay samples from stereo to original channel layout.
 */
#include "ac3dec.h"
#include "eac3dec.c"
#include "ac3dec.c"

static const AVOption options[] = {
    { "cons_noisegen", "enable consistent noise generation", OFFSET(consistent_noise_generation), AV_OPT_TYPE_BOOL, {0 }, 0, 1, PAR },
    { "drc_scale", "percentage of dynamic range compression to apply", OFFSET(drc_scale), AV_OPT_TYPE_FLOAT, {0x3ff0000000000000}, 0.0, 6.0, PAR },
    { "heavy_compr", "enable heavy dynamic range compression", OFFSET(heavy_compression), AV_OPT_TYPE_BOOL, {0 }, 0, 1, PAR },
    { "target_level", "target level in -dBFS (0 not applied)", OFFSET(target_level), AV_OPT_TYPE_INT, {0 }, -31, 0, PAR },

{"dmix_mode", "Preferred Stereo Downmix Mode", OFFSET(preferred_stereo_downmix), AV_OPT_TYPE_INT, {-1 }, -1, 2, 0, "dmix_mode"},
{"ltrt_cmixlev",   "Lt/Rt Center Mix Level",   OFFSET(ltrt_center_mix_level),    AV_OPT_TYPE_FLOAT, {0xbff0000000000000 }, -1.0, 2.0, 0},
{"ltrt_surmixlev", "Lt/Rt Surround Mix Level", OFFSET(ltrt_surround_mix_level),  AV_OPT_TYPE_FLOAT, {0xbff0000000000000 }, -1.0, 2.0, 0},
{"loro_cmixlev",   "Lo/Ro Center Mix Level",   OFFSET(loro_center_mix_level),    AV_OPT_TYPE_FLOAT, {0xbff0000000000000 }, -1.0, 2.0, 0},
{"loro_surmixlev", "Lo/Ro Surround Mix Level", OFFSET(loro_surround_mix_level),  AV_OPT_TYPE_FLOAT, {0xbff0000000000000 }, -1.0, 2.0, 0},

    { NULL},
};

static const AVClass ac3_decoder_class = {
    "AC3 decoder",
    av_default_item_name,
    options,
    LIBAVUTIL_VERSION_INT,

};

static const enum AVSampleFormat tmp__0[] = { AV_SAMPLE_FMT_FLTP,
                                                      AV_SAMPLE_FMT_NONE };

AVCodec ff_ac3_decoder = {
    "ac3",
    NULL_IF_CONFIG_SMALL("ATSC A/52A (AC-3)"),
    AVMEDIA_TYPE_AUDIO,
    AV_CODEC_ID_AC3,
    AV_CODEC_CAP_DR1,
    0, 0, 0, tmp__0,
    0, 0, &ac3_decoder_class,
    0, 0, sizeof (AC3DecodeContext),
    0, 0, 0, 0, 0, ac3_decode_init,
    0, 0, ac3_decode_frame,
    ac3_decode_end,

};

#if CONFIG_EAC3_DECODER
static const AVClass eac3_decoder_class = {
    "E-AC3 decoder",
    av_default_item_name,
    options,
    LIBAVUTIL_VERSION_INT,

};

static const enum AVSampleFormat tmp__1[] = { AV_SAMPLE_FMT_FLTP,
                                                      AV_SAMPLE_FMT_NONE };

AVCodec ff_eac3_decoder = {
    "eac3",
    NULL_IF_CONFIG_SMALL("ATSC A/52B (AC-3, E-AC-3)"),
    AVMEDIA_TYPE_AUDIO,
    AV_CODEC_ID_EAC3,
    AV_CODEC_CAP_DR1,
    0, 0, 0, tmp__1,
    0, 0, &eac3_decoder_class,
    0, 0, sizeof (AC3DecodeContext),
    0, 0, 0, 0, 0, ac3_decode_init,
    0, 0, ac3_decode_frame,
    ac3_decode_end,

};
#endif
