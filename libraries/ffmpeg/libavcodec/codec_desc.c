/*
 * This file is part of FFmpeg.
 *
 * This table was generated from the long and short names of AVCodecs
 * please see the respective codec sources for authorship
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

#include <string.h>

#include "libavutil/common.h"
#include "libavutil/internal.h"
#include "avcodec.h"
#include "profiles.h"
#include "version.h"

/* Xbox 360 (C89, through c99-to-c89): a macro, MT, made each list of MIME types a compound literal; each is an
   array of its own here */
static const char *const mt_image_jpeg[] = { "image/jpeg", NULL };
static const char *const mt_image_png[] = { "image/png", NULL };
static const char *const mt_image_x_portable_pixmap[] = { "image/x-portable-pixmap", NULL };
static const char *const mt_image_x_ms_bmp[] = { "image/x-ms-bmp", NULL };
static const char *const mt_image_jp2[] = { "image/jp2", NULL };
static const char *const mt_image_x_targa[] = { "image/x-targa", "image/x-tga", NULL };
static const char *const mt_image_tiff[] = { "image/tiff", NULL };
static const char *const mt_image_gif[] = { "image/gif", NULL };
static const char *const mt_image_x_pcx[] = { "image/x-pcx", NULL };
static const char *const mt_image_x_xwindowdump[] = { "image/x-xwindowdump", NULL };
static const char *const mt_image_x_xbitmap[] = { "image/x-xbitmap", NULL };
static const char *const mt_image_webp[] = { "image/webp", NULL };
static const char *const mt_image_x_xpixmap[] = { "image/x-xpixmap", NULL };
static const char *const mt_image_svg_xml[] = { "image/svg+xml", NULL };
static const char *const mt_application_x_truetype_font[] = { "application/x-truetype-font", "application/x-font", NULL };
static const char *const mt_application_vnd_ms_opentype[] = { "application/vnd.ms-opentype", NULL };
static const char *const mt_application_octet_stream[] = { "application/octet-stream", NULL };

static const AVCodecDescriptor codec_descriptors[] = {
    /* video codecs */
    {
        AV_CODEC_ID_MPEG1VIDEO,
        AVMEDIA_TYPE_VIDEO,
        "mpeg1video",
        NULL_IF_CONFIG_SMALL("MPEG-1 video"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
    
    },
    {
        AV_CODEC_ID_MPEG2VIDEO,
        AVMEDIA_TYPE_VIDEO,
        "mpeg2video",
        NULL_IF_CONFIG_SMALL("MPEG-2 video"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
        0, NULL_IF_CONFIG_SMALL(ff_mpeg2_video_profiles),
    
    },
    {
        AV_CODEC_ID_H261,
        AVMEDIA_TYPE_VIDEO,
        "h261",
        NULL_IF_CONFIG_SMALL("H.261"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_H263,
        AVMEDIA_TYPE_VIDEO,
        "h263",
        NULL_IF_CONFIG_SMALL("H.263 / H.263-1996, H.263+ / H.263-1998 / H.263 version 2"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
    
    },
    {
        AV_CODEC_ID_RV10,
        AVMEDIA_TYPE_VIDEO,
        "rv10",
        NULL_IF_CONFIG_SMALL("RealVideo 1.0"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_RV20,
        AVMEDIA_TYPE_VIDEO,
        "rv20",
        NULL_IF_CONFIG_SMALL("RealVideo 2.0"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
    
    },
    {
        AV_CODEC_ID_MJPEG,
        AVMEDIA_TYPE_VIDEO,
        "mjpeg",
        NULL_IF_CONFIG_SMALL("Motion JPEG"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
        mt_image_jpeg,
    
    },
    {
        AV_CODEC_ID_MJPEGB,
        AVMEDIA_TYPE_VIDEO,
        "mjpegb",
        NULL_IF_CONFIG_SMALL("Apple MJPEG-B"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_LJPEG,
        AVMEDIA_TYPE_VIDEO,
        "ljpeg",
        NULL_IF_CONFIG_SMALL("Lossless JPEG"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_SP5X,
        AVMEDIA_TYPE_VIDEO,
        "sp5x",
        NULL_IF_CONFIG_SMALL("Sunplus JPEG (SP5X)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_JPEGLS,
        AVMEDIA_TYPE_VIDEO,
        "jpegls",
        NULL_IF_CONFIG_SMALL("JPEG-LS"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY |
                     AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MPEG4,
        AVMEDIA_TYPE_VIDEO,
        "mpeg4",
        NULL_IF_CONFIG_SMALL("MPEG-4 part 2"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
        0, NULL_IF_CONFIG_SMALL(ff_mpeg4_video_profiles),
    
    },
    {
        AV_CODEC_ID_RAWVIDEO,
        AVMEDIA_TYPE_VIDEO,
        "rawvideo",
        NULL_IF_CONFIG_SMALL("raw video"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MSMPEG4V1,
        AVMEDIA_TYPE_VIDEO,
        "msmpeg4v1",
        NULL_IF_CONFIG_SMALL("MPEG-4 part 2 Microsoft variant version 1"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MSMPEG4V2,
        AVMEDIA_TYPE_VIDEO,
        "msmpeg4v2",
        NULL_IF_CONFIG_SMALL("MPEG-4 part 2 Microsoft variant version 2"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MSMPEG4V3,
        AVMEDIA_TYPE_VIDEO,
        "msmpeg4v3",
        NULL_IF_CONFIG_SMALL("MPEG-4 part 2 Microsoft variant version 3"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_WMV1,
        AVMEDIA_TYPE_VIDEO,
        "wmv1",
        NULL_IF_CONFIG_SMALL("Windows Media Video 7"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_WMV2,
        AVMEDIA_TYPE_VIDEO,
        "wmv2",
        NULL_IF_CONFIG_SMALL("Windows Media Video 8"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_H263P,
        AVMEDIA_TYPE_VIDEO,
        "h263p",
        NULL_IF_CONFIG_SMALL("H.263+ / H.263-1998 / H.263 version 2"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
    
    },
    {
        AV_CODEC_ID_H263I,
        AVMEDIA_TYPE_VIDEO,
        "h263i",
        NULL_IF_CONFIG_SMALL("Intel H.263"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
    
    },
    {
        AV_CODEC_ID_FLV1,
        AVMEDIA_TYPE_VIDEO,
        "flv1",
        NULL_IF_CONFIG_SMALL("FLV / Sorenson Spark / Sorenson H.263 (Flash Video)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SVQ1,
        AVMEDIA_TYPE_VIDEO,
        "svq1",
        NULL_IF_CONFIG_SMALL("Sorenson Vector Quantizer 1 / Sorenson Video 1 / SVQ1"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SVQ3,
        AVMEDIA_TYPE_VIDEO,
        "svq3",
        NULL_IF_CONFIG_SMALL("Sorenson Vector Quantizer 3 / Sorenson Video 3 / SVQ3"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
    
    },
    {
        AV_CODEC_ID_DVVIDEO,
        AVMEDIA_TYPE_VIDEO,
        "dvvideo",
        NULL_IF_CONFIG_SMALL("DV (Digital Video)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_HUFFYUV,
        AVMEDIA_TYPE_VIDEO,
        "huffyuv",
        NULL_IF_CONFIG_SMALL("HuffYUV"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_CYUV,
        AVMEDIA_TYPE_VIDEO,
        "cyuv",
        NULL_IF_CONFIG_SMALL("Creative YUV (CYUV)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_H264,
        AVMEDIA_TYPE_VIDEO,
        "h264",
        NULL_IF_CONFIG_SMALL("H.264 / AVC / MPEG-4 AVC / MPEG-4 part 10"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_LOSSLESS | AV_CODEC_PROP_REORDER,
        0, NULL_IF_CONFIG_SMALL(ff_h264_profiles),
    
    },
    {
        AV_CODEC_ID_INDEO3,
        AVMEDIA_TYPE_VIDEO,
        "indeo3",
        NULL_IF_CONFIG_SMALL("Intel Indeo 3"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_VP3,
        AVMEDIA_TYPE_VIDEO,
        "vp3",
        NULL_IF_CONFIG_SMALL("On2 VP3"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_THEORA,
        AVMEDIA_TYPE_VIDEO,
        "theora",
        NULL_IF_CONFIG_SMALL("Theora"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ASV1,
        AVMEDIA_TYPE_VIDEO,
        "asv1",
        NULL_IF_CONFIG_SMALL("ASUS V1"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ASV2,
        AVMEDIA_TYPE_VIDEO,
        "asv2",
        NULL_IF_CONFIG_SMALL("ASUS V2"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_FFV1,
        AVMEDIA_TYPE_VIDEO,
        "ffv1",
        NULL_IF_CONFIG_SMALL("FFmpeg video codec #1"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_4XM,
        AVMEDIA_TYPE_VIDEO,
        "4xm",
        NULL_IF_CONFIG_SMALL("4X Movie"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_VCR1,
        AVMEDIA_TYPE_VIDEO,
        "vcr1",
        NULL_IF_CONFIG_SMALL("ATI VCR1"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_CLJR,
        AVMEDIA_TYPE_VIDEO,
        "cljr",
        NULL_IF_CONFIG_SMALL("Cirrus Logic AccuPak"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MDEC,
        AVMEDIA_TYPE_VIDEO,
        "mdec",
        NULL_IF_CONFIG_SMALL("Sony PlayStation MDEC (Motion DECoder)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ROQ,
        AVMEDIA_TYPE_VIDEO,
        "roq",
        NULL_IF_CONFIG_SMALL("id RoQ video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_INTERPLAY_VIDEO,
        AVMEDIA_TYPE_VIDEO,
        "interplayvideo",
        NULL_IF_CONFIG_SMALL("Interplay MVE video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_XAN_WC3,
        AVMEDIA_TYPE_VIDEO,
        "xan_wc3",
        NULL_IF_CONFIG_SMALL("Wing Commander III / Xan"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_XAN_WC4,
        AVMEDIA_TYPE_VIDEO,
        "xan_wc4",
        NULL_IF_CONFIG_SMALL("Wing Commander IV / Xxan"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_RPZA,
        AVMEDIA_TYPE_VIDEO,
        "rpza",
        NULL_IF_CONFIG_SMALL("QuickTime video (RPZA)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_CINEPAK,
        AVMEDIA_TYPE_VIDEO,
        "cinepak",
        NULL_IF_CONFIG_SMALL("Cinepak"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_WS_VQA,
        AVMEDIA_TYPE_VIDEO,
        "ws_vqa",
        NULL_IF_CONFIG_SMALL("Westwood Studios VQA (Vector Quantized Animation) video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MSRLE,
        AVMEDIA_TYPE_VIDEO,
        "msrle",
        NULL_IF_CONFIG_SMALL("Microsoft RLE"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MSVIDEO1,
        AVMEDIA_TYPE_VIDEO,
        "msvideo1",
        NULL_IF_CONFIG_SMALL("Microsoft Video 1"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_IDCIN,
        AVMEDIA_TYPE_VIDEO,
        "idcin",
        NULL_IF_CONFIG_SMALL("id Quake II CIN video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_8BPS,
        AVMEDIA_TYPE_VIDEO,
        "8bps",
        NULL_IF_CONFIG_SMALL("QuickTime 8BPS video"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_SMC,
        AVMEDIA_TYPE_VIDEO,
        "smc",
        NULL_IF_CONFIG_SMALL("QuickTime Graphics (SMC)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_FLIC,
        AVMEDIA_TYPE_VIDEO,
        "flic",
        NULL_IF_CONFIG_SMALL("Autodesk Animator Flic video"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_TRUEMOTION1,
        AVMEDIA_TYPE_VIDEO,
        "truemotion1",
        NULL_IF_CONFIG_SMALL("Duck TrueMotion 1.0"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_VMDVIDEO,
        AVMEDIA_TYPE_VIDEO,
        "vmdvideo",
        NULL_IF_CONFIG_SMALL("Sierra VMD video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MSZH,
        AVMEDIA_TYPE_VIDEO,
        "mszh",
        NULL_IF_CONFIG_SMALL("LCL (LossLess Codec Library) MSZH"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_ZLIB,
        AVMEDIA_TYPE_VIDEO,
        "zlib",
        NULL_IF_CONFIG_SMALL("LCL (LossLess Codec Library) ZLIB"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_QTRLE,
        AVMEDIA_TYPE_VIDEO,
        "qtrle",
        NULL_IF_CONFIG_SMALL("QuickTime Animation (RLE) video"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_TSCC,
        AVMEDIA_TYPE_VIDEO,
        "tscc",
        NULL_IF_CONFIG_SMALL("TechSmith Screen Capture Codec"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_ULTI,
        AVMEDIA_TYPE_VIDEO,
        "ulti",
        NULL_IF_CONFIG_SMALL("IBM UltiMotion"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_QDRAW,
        AVMEDIA_TYPE_VIDEO,
        "qdraw",
        NULL_IF_CONFIG_SMALL("Apple QuickDraw"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_VIXL,
        AVMEDIA_TYPE_VIDEO,
        "vixl",
        NULL_IF_CONFIG_SMALL("Miro VideoXL"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_QPEG,
        AVMEDIA_TYPE_VIDEO,
        "qpeg",
        NULL_IF_CONFIG_SMALL("Q-team QPEG"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_PNG,
        AVMEDIA_TYPE_VIDEO,
        "png",
        NULL_IF_CONFIG_SMALL("PNG (Portable Network Graphics) image"),
        AV_CODEC_PROP_LOSSLESS,
        mt_image_png,
    
    },
    {
        AV_CODEC_ID_PPM,
        AVMEDIA_TYPE_VIDEO,
        "ppm",
        NULL_IF_CONFIG_SMALL("PPM (Portable PixelMap) image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PBM,
        AVMEDIA_TYPE_VIDEO,
        "pbm",
        NULL_IF_CONFIG_SMALL("PBM (Portable BitMap) image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PGM,
        AVMEDIA_TYPE_VIDEO,
        "pgm",
        NULL_IF_CONFIG_SMALL("PGM (Portable GrayMap) image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PGMYUV,
        AVMEDIA_TYPE_VIDEO,
        "pgmyuv",
        NULL_IF_CONFIG_SMALL("PGMYUV (Portable GrayMap YUV) image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PAM,
        AVMEDIA_TYPE_VIDEO,
        "pam",
        NULL_IF_CONFIG_SMALL("PAM (Portable AnyMap) image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
        mt_image_x_portable_pixmap,
    
    },
    {
        AV_CODEC_ID_FFVHUFF,
        AVMEDIA_TYPE_VIDEO,
        "ffvhuff",
        NULL_IF_CONFIG_SMALL("Huffyuv FFmpeg variant"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_RV30,
        AVMEDIA_TYPE_VIDEO,
        "rv30",
        NULL_IF_CONFIG_SMALL("RealVideo 3.0"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
    
    },
    {
        AV_CODEC_ID_RV40,
        AVMEDIA_TYPE_VIDEO,
        "rv40",
        NULL_IF_CONFIG_SMALL("RealVideo 4.0"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
    
    },
    {
        AV_CODEC_ID_VC1,
        AVMEDIA_TYPE_VIDEO,
        "vc1",
        NULL_IF_CONFIG_SMALL("SMPTE VC-1"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
        0, NULL_IF_CONFIG_SMALL(ff_vc1_profiles),
    
    },
    {
        AV_CODEC_ID_WMV3,
        AVMEDIA_TYPE_VIDEO,
        "wmv3",
        NULL_IF_CONFIG_SMALL("Windows Media Video 9"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
        0, NULL_IF_CONFIG_SMALL(ff_vc1_profiles),
    
    },
    {
        AV_CODEC_ID_LOCO,
        AVMEDIA_TYPE_VIDEO,
        "loco",
        NULL_IF_CONFIG_SMALL("LOCO"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_WNV1,
        AVMEDIA_TYPE_VIDEO,
        "wnv1",
        NULL_IF_CONFIG_SMALL("Winnov WNV1"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_AASC,
        AVMEDIA_TYPE_VIDEO,
        "aasc",
        NULL_IF_CONFIG_SMALL("Autodesk RLE"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_INDEO2,
        AVMEDIA_TYPE_VIDEO,
        "indeo2",
        NULL_IF_CONFIG_SMALL("Intel Indeo 2"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_FRAPS,
        AVMEDIA_TYPE_VIDEO,
        "fraps",
        NULL_IF_CONFIG_SMALL("Fraps"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_TRUEMOTION2,
        AVMEDIA_TYPE_VIDEO,
        "truemotion2",
        NULL_IF_CONFIG_SMALL("Duck TrueMotion 2.0"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_BMP,
        AVMEDIA_TYPE_VIDEO,
        "bmp",
        NULL_IF_CONFIG_SMALL("BMP (Windows and OS/2 bitmap)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
        mt_image_x_ms_bmp,
    
    },
    {
        AV_CODEC_ID_CSCD,
        AVMEDIA_TYPE_VIDEO,
        "cscd",
        NULL_IF_CONFIG_SMALL("CamStudio"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MMVIDEO,
        AVMEDIA_TYPE_VIDEO,
        "mmvideo",
        NULL_IF_CONFIG_SMALL("American Laser Games MM Video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ZMBV,
        AVMEDIA_TYPE_VIDEO,
        "zmbv",
        NULL_IF_CONFIG_SMALL("Zip Motion Blocks Video"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_AVS,
        AVMEDIA_TYPE_VIDEO,
        "avs",
        NULL_IF_CONFIG_SMALL("AVS (Audio Video Standard) video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SMACKVIDEO,
        AVMEDIA_TYPE_VIDEO,
        "smackvideo",
        NULL_IF_CONFIG_SMALL("Smacker video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_NUV,
        AVMEDIA_TYPE_VIDEO,
        "nuv",
        NULL_IF_CONFIG_SMALL("NuppelVideo/RTJPEG"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_KMVC,
        AVMEDIA_TYPE_VIDEO,
        "kmvc",
        NULL_IF_CONFIG_SMALL("Karl Morton's video codec"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_FLASHSV,
        AVMEDIA_TYPE_VIDEO,
        "flashsv",
        NULL_IF_CONFIG_SMALL("Flash Screen Video v1"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_CAVS,
        AVMEDIA_TYPE_VIDEO,
        "cavs",
        NULL_IF_CONFIG_SMALL("Chinese AVS (Audio Video Standard) (AVS1-P2, JiZhun profile)"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
    
    },
    {
        AV_CODEC_ID_JPEG2000,
        AVMEDIA_TYPE_VIDEO,
        "jpeg2000",
        NULL_IF_CONFIG_SMALL("JPEG 2000"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY |
                     AV_CODEC_PROP_LOSSLESS,
        mt_image_jp2,
        NULL_IF_CONFIG_SMALL(ff_jpeg2000_profiles),
    
    },
    {
        AV_CODEC_ID_VMNC,
        AVMEDIA_TYPE_VIDEO,
        "vmnc",
        NULL_IF_CONFIG_SMALL("VMware Screen Codec / VMware Video"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_VP5,
        AVMEDIA_TYPE_VIDEO,
        "vp5",
        NULL_IF_CONFIG_SMALL("On2 VP5"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_VP6,
        AVMEDIA_TYPE_VIDEO,
        "vp6",
        NULL_IF_CONFIG_SMALL("On2 VP6"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_VP6F,
        AVMEDIA_TYPE_VIDEO,
        "vp6f",
        NULL_IF_CONFIG_SMALL("On2 VP6 (Flash version)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TARGA,
        AVMEDIA_TYPE_VIDEO,
        "targa",
        NULL_IF_CONFIG_SMALL("Truevision Targa image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
        mt_image_x_targa,
    
    },
    {
        AV_CODEC_ID_DSICINVIDEO,
        AVMEDIA_TYPE_VIDEO,
        "dsicinvideo",
        NULL_IF_CONFIG_SMALL("Delphine Software International CIN video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TIERTEXSEQVIDEO,
        AVMEDIA_TYPE_VIDEO,
        "tiertexseqvideo",
        NULL_IF_CONFIG_SMALL("Tiertex Limited SEQ video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TIFF,
        AVMEDIA_TYPE_VIDEO,
        "tiff",
        NULL_IF_CONFIG_SMALL("TIFF image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
        mt_image_tiff,
    
    },
    {
        AV_CODEC_ID_GIF,
        AVMEDIA_TYPE_VIDEO,
        "gif",
        NULL_IF_CONFIG_SMALL("GIF (Graphics Interchange Format)"),
        AV_CODEC_PROP_LOSSLESS,
        mt_image_gif,
    
    },
    {
        AV_CODEC_ID_DXA,
        AVMEDIA_TYPE_VIDEO,
        "dxa",
        NULL_IF_CONFIG_SMALL("Feeble Files/ScummVM DXA"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_DNXHD,
        AVMEDIA_TYPE_VIDEO,
        "dnxhd",
        NULL_IF_CONFIG_SMALL("VC3/DNxHD"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
        0, NULL_IF_CONFIG_SMALL(ff_dnxhd_profiles),
    
    },
    {
        AV_CODEC_ID_THP,
        AVMEDIA_TYPE_VIDEO,
        "thp",
        NULL_IF_CONFIG_SMALL("Nintendo Gamecube THP video"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SGI,
        AVMEDIA_TYPE_VIDEO,
        "sgi",
        NULL_IF_CONFIG_SMALL("SGI image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_C93,
        AVMEDIA_TYPE_VIDEO,
        "c93",
        NULL_IF_CONFIG_SMALL("Interplay C93"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_BETHSOFTVID,
        AVMEDIA_TYPE_VIDEO,
        "bethsoftvid",
        NULL_IF_CONFIG_SMALL("Bethesda VID video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_PTX,
        AVMEDIA_TYPE_VIDEO,
        "ptx",
        NULL_IF_CONFIG_SMALL("V.Flash PTX image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TXD,
        AVMEDIA_TYPE_VIDEO,
        "txd",
        NULL_IF_CONFIG_SMALL("Renderware TXD (TeXture Dictionary) image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_VP6A,
        AVMEDIA_TYPE_VIDEO,
        "vp6a",
        NULL_IF_CONFIG_SMALL("On2 VP6 (Flash version, with alpha channel)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_AMV,
        AVMEDIA_TYPE_VIDEO,
        "amv",
        NULL_IF_CONFIG_SMALL("AMV Video"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_VB,
        AVMEDIA_TYPE_VIDEO,
        "vb",
        NULL_IF_CONFIG_SMALL("Beam Software VB"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_PCX,
        AVMEDIA_TYPE_VIDEO,
        "pcx",
        NULL_IF_CONFIG_SMALL("PC Paintbrush PCX image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
        mt_image_x_pcx,
    
    },
    {
        AV_CODEC_ID_SUNRAST,
        AVMEDIA_TYPE_VIDEO,
        "sunrast",
        NULL_IF_CONFIG_SMALL("Sun Rasterfile image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_INDEO4,
        AVMEDIA_TYPE_VIDEO,
        "indeo4",
        NULL_IF_CONFIG_SMALL("Intel Indeo Video Interactive 4"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_INDEO5,
        AVMEDIA_TYPE_VIDEO,
        "indeo5",
        NULL_IF_CONFIG_SMALL("Intel Indeo Video Interactive 5"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MIMIC,
        AVMEDIA_TYPE_VIDEO,
        "mimic",
        NULL_IF_CONFIG_SMALL("Mimic"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_RL2,
        AVMEDIA_TYPE_VIDEO,
        "rl2",
        NULL_IF_CONFIG_SMALL("RL2 video"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ESCAPE124,
        AVMEDIA_TYPE_VIDEO,
        "escape124",
        NULL_IF_CONFIG_SMALL("Escape 124"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_DIRAC,
        AVMEDIA_TYPE_VIDEO,
        "dirac",
        NULL_IF_CONFIG_SMALL("Dirac"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_LOSSLESS | AV_CODEC_PROP_REORDER,
    
    },
    {
        AV_CODEC_ID_BFI,
        AVMEDIA_TYPE_VIDEO,
        "bfi",
        NULL_IF_CONFIG_SMALL("Brute Force & Ignorance"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_CMV,
        AVMEDIA_TYPE_VIDEO,
        "cmv",
        NULL_IF_CONFIG_SMALL("Electronic Arts CMV video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MOTIONPIXELS,
        AVMEDIA_TYPE_VIDEO,
        "motionpixels",
        NULL_IF_CONFIG_SMALL("Motion Pixels video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TGV,
        AVMEDIA_TYPE_VIDEO,
        "tgv",
        NULL_IF_CONFIG_SMALL("Electronic Arts TGV video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TGQ,
        AVMEDIA_TYPE_VIDEO,
        "tgq",
        NULL_IF_CONFIG_SMALL("Electronic Arts TGQ video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TQI,
        AVMEDIA_TYPE_VIDEO,
        "tqi",
        NULL_IF_CONFIG_SMALL("Electronic Arts TQI video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_AURA,
        AVMEDIA_TYPE_VIDEO,
        "aura",
        NULL_IF_CONFIG_SMALL("Auravision AURA"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_AURA2,
        AVMEDIA_TYPE_VIDEO,
        "aura2",
        NULL_IF_CONFIG_SMALL("Auravision Aura 2"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_V210X,
        AVMEDIA_TYPE_VIDEO,
        "v210x",
        NULL_IF_CONFIG_SMALL("Uncompressed 4:2:2 10-bit"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_TMV,
        AVMEDIA_TYPE_VIDEO,
        "tmv",
        NULL_IF_CONFIG_SMALL("8088flex TMV"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_V210,
        AVMEDIA_TYPE_VIDEO,
        "v210",
        NULL_IF_CONFIG_SMALL("Uncompressed 4:2:2 10-bit"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_DPX,
        AVMEDIA_TYPE_VIDEO,
        "dpx",
        NULL_IF_CONFIG_SMALL("DPX (Digital Picture Exchange) image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MAD,
        AVMEDIA_TYPE_VIDEO,
        "mad",
        NULL_IF_CONFIG_SMALL("Electronic Arts Madcow Video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_FRWU,
        AVMEDIA_TYPE_VIDEO,
        "frwu",
        NULL_IF_CONFIG_SMALL("Forward Uncompressed"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_FLASHSV2,
        AVMEDIA_TYPE_VIDEO,
        "flashsv2",
        NULL_IF_CONFIG_SMALL("Flash Screen Video v2"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_CDGRAPHICS,
        AVMEDIA_TYPE_VIDEO,
        "cdgraphics",
        NULL_IF_CONFIG_SMALL("CD Graphics video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_R210,
        AVMEDIA_TYPE_VIDEO,
        "r210",
        NULL_IF_CONFIG_SMALL("Uncompressed RGB 10-bit"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_ANM,
        AVMEDIA_TYPE_VIDEO,
        "anm",
        NULL_IF_CONFIG_SMALL("Deluxe Paint Animation"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_BINKVIDEO,
        AVMEDIA_TYPE_VIDEO,
        "binkvideo",
        NULL_IF_CONFIG_SMALL("Bink video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_IFF_ILBM,
        AVMEDIA_TYPE_VIDEO,
        "iff_ilbm",
        NULL_IF_CONFIG_SMALL("IFF ACBM/ANIM/DEEP/ILBM/PBM/RGB8/RGBN"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_KGV1,
        AVMEDIA_TYPE_VIDEO,
        "kgv1",
        NULL_IF_CONFIG_SMALL("Kega Game Video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_YOP,
        AVMEDIA_TYPE_VIDEO,
        "yop",
        NULL_IF_CONFIG_SMALL("Psygnosis YOP Video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_VP8,
        AVMEDIA_TYPE_VIDEO,
        "vp8",
        NULL_IF_CONFIG_SMALL("On2 VP8"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_PICTOR,
        AVMEDIA_TYPE_VIDEO,
        "pictor",
        NULL_IF_CONFIG_SMALL("Pictor/PC Paint"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ANSI,
        AVMEDIA_TYPE_VIDEO,
        "ansi",
        NULL_IF_CONFIG_SMALL("ASCII/ANSI art"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_A64_MULTI,
        AVMEDIA_TYPE_VIDEO,
        "a64_multi",
        NULL_IF_CONFIG_SMALL("Multicolor charset for Commodore 64"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_A64_MULTI5,
        AVMEDIA_TYPE_VIDEO,
        "a64_multi5",
        NULL_IF_CONFIG_SMALL("Multicolor charset for Commodore 64, extended with 5th color (colram)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_R10K,
        AVMEDIA_TYPE_VIDEO,
        "r10k",
        NULL_IF_CONFIG_SMALL("AJA Kona 10-bit RGB Codec"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MXPEG,
        AVMEDIA_TYPE_VIDEO,
        "mxpeg",
        NULL_IF_CONFIG_SMALL("Mobotix MxPEG video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_LAGARITH,
        AVMEDIA_TYPE_VIDEO,
        "lagarith",
        NULL_IF_CONFIG_SMALL("Lagarith lossless"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PRORES,
        AVMEDIA_TYPE_VIDEO,
        "prores",
        NULL_IF_CONFIG_SMALL("Apple ProRes (iCodec Pro)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_JV,
        AVMEDIA_TYPE_VIDEO,
        "jv",
        NULL_IF_CONFIG_SMALL("Bitmap Brothers JV video"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_DFA,
        AVMEDIA_TYPE_VIDEO,
        "dfa",
        NULL_IF_CONFIG_SMALL("Chronomaster DFA"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_WMV3IMAGE,
        AVMEDIA_TYPE_VIDEO,
        "wmv3image",
        NULL_IF_CONFIG_SMALL("Windows Media Video 9 Image"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_VC1IMAGE,
        AVMEDIA_TYPE_VIDEO,
        "vc1image",
        NULL_IF_CONFIG_SMALL("Windows Media Video 9 Image v2"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_UTVIDEO,
        AVMEDIA_TYPE_VIDEO,
        "utvideo",
        NULL_IF_CONFIG_SMALL("Ut Video"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_BMV_VIDEO,
        AVMEDIA_TYPE_VIDEO,
        "bmv_video",
        NULL_IF_CONFIG_SMALL("Discworld II BMV video"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_VBLE,
        AVMEDIA_TYPE_VIDEO,
        "vble",
        NULL_IF_CONFIG_SMALL("VBLE Lossless Codec"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_DXTORY,
        AVMEDIA_TYPE_VIDEO,
        "dxtory",
        NULL_IF_CONFIG_SMALL("Dxtory"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_V410,
        AVMEDIA_TYPE_VIDEO,
        "v410",
        NULL_IF_CONFIG_SMALL("Uncompressed 4:4:4 10-bit"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_XWD,
        AVMEDIA_TYPE_VIDEO,
        "xwd",
        NULL_IF_CONFIG_SMALL("XWD (X Window Dump) image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
        mt_image_x_xwindowdump,
    
    },
    {
        AV_CODEC_ID_CDXL,
        AVMEDIA_TYPE_VIDEO,
        "cdxl",
        NULL_IF_CONFIG_SMALL("Commodore CDXL video"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_XBM,
        AVMEDIA_TYPE_VIDEO,
        "xbm",
        NULL_IF_CONFIG_SMALL("XBM (X BitMap) image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
        mt_image_x_xbitmap,
    
    },
    {
        AV_CODEC_ID_ZEROCODEC,
        AVMEDIA_TYPE_VIDEO,
        "zerocodec",
        NULL_IF_CONFIG_SMALL("ZeroCodec Lossless Video"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MSS1,
        AVMEDIA_TYPE_VIDEO,
        "mss1",
        NULL_IF_CONFIG_SMALL("MS Screen 1"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MSA1,
        AVMEDIA_TYPE_VIDEO,
        "msa1",
        NULL_IF_CONFIG_SMALL("MS ATC Screen"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TSCC2,
        AVMEDIA_TYPE_VIDEO,
        "tscc2",
        NULL_IF_CONFIG_SMALL("TechSmith Screen Codec 2"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MTS2,
        AVMEDIA_TYPE_VIDEO,
        "mts2",
        NULL_IF_CONFIG_SMALL("MS Expression Encoder Screen"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_CLLC,
        AVMEDIA_TYPE_VIDEO,
        "cllc",
        NULL_IF_CONFIG_SMALL("Canopus Lossless Codec"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MSS2,
        AVMEDIA_TYPE_VIDEO,
        "mss2",
        NULL_IF_CONFIG_SMALL("MS Windows Media Video V9 Screen"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_VP9,
        AVMEDIA_TYPE_VIDEO,
        "vp9",
        NULL_IF_CONFIG_SMALL("Google VP9"),
        AV_CODEC_PROP_LOSSY,
        0, NULL_IF_CONFIG_SMALL(ff_vp9_profiles),
    
    },
    {
        AV_CODEC_ID_AIC,
        AVMEDIA_TYPE_VIDEO,
        "aic",
        NULL_IF_CONFIG_SMALL("Apple Intermediate Codec"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ESCAPE130,
        AVMEDIA_TYPE_VIDEO,
        "escape130",
        NULL_IF_CONFIG_SMALL("Escape 130"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_G2M,
        AVMEDIA_TYPE_VIDEO,
        "g2m",
        NULL_IF_CONFIG_SMALL("Go2Meeting"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_WEBP,
        AVMEDIA_TYPE_VIDEO,
        "webp",
        NULL_IF_CONFIG_SMALL("WebP"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY |
                     AV_CODEC_PROP_LOSSLESS,
        mt_image_webp,
    
    },
    {
        AV_CODEC_ID_HNM4_VIDEO,
        AVMEDIA_TYPE_VIDEO,
        "hnm4video",
        NULL_IF_CONFIG_SMALL("HNM 4 video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_HEVC,
        AVMEDIA_TYPE_VIDEO,
        "hevc",
        NULL_IF_CONFIG_SMALL("H.265 / HEVC (High Efficiency Video Coding)"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_REORDER,
        0, NULL_IF_CONFIG_SMALL(ff_hevc_profiles),
    
    },
    {
        AV_CODEC_ID_FIC,
        AVMEDIA_TYPE_VIDEO,
        "fic",
        NULL_IF_CONFIG_SMALL("Mirillis FIC"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ALIAS_PIX,
        AVMEDIA_TYPE_VIDEO,
        "alias_pix",
        NULL_IF_CONFIG_SMALL("Alias/Wavefront PIX image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_BRENDER_PIX,
        AVMEDIA_TYPE_VIDEO,
        "brender_pix",
        NULL_IF_CONFIG_SMALL("BRender PIX image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PAF_VIDEO,
        AVMEDIA_TYPE_VIDEO,
        "paf_video",
        NULL_IF_CONFIG_SMALL("Amazing Studio Packed Animation File Video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_EXR,
        AVMEDIA_TYPE_VIDEO,
        "exr",
        NULL_IF_CONFIG_SMALL("OpenEXR image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY |
                     AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_VP7,
        AVMEDIA_TYPE_VIDEO,
        "vp7",
        NULL_IF_CONFIG_SMALL("On2 VP7"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SANM,
        AVMEDIA_TYPE_VIDEO,
        "sanm",
        NULL_IF_CONFIG_SMALL("LucasArts SANM/SMUSH video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SGIRLE,
        AVMEDIA_TYPE_VIDEO,
        "sgirle",
        NULL_IF_CONFIG_SMALL("SGI RLE 8-bit"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MVC1,
        AVMEDIA_TYPE_VIDEO,
        "mvc1",
        NULL_IF_CONFIG_SMALL("Silicon Graphics Motion Video Compressor 1"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MVC2,
        AVMEDIA_TYPE_VIDEO,
        "mvc2",
        NULL_IF_CONFIG_SMALL("Silicon Graphics Motion Video Compressor 2"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_HQX,
        AVMEDIA_TYPE_VIDEO,
        "hqx",
        NULL_IF_CONFIG_SMALL("Canopus HQX"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TDSC,
        AVMEDIA_TYPE_VIDEO,
        "tdsc",
        NULL_IF_CONFIG_SMALL("TDSC"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_HQ_HQA,
        AVMEDIA_TYPE_VIDEO,
        "hq_hqa",
        NULL_IF_CONFIG_SMALL("Canopus HQ/HQA"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_HAP,
        AVMEDIA_TYPE_VIDEO,
        "hap",
        NULL_IF_CONFIG_SMALL("Vidvox Hap"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_DDS,
        AVMEDIA_TYPE_VIDEO,
        "dds",
        NULL_IF_CONFIG_SMALL("DirectDraw Surface image decoder"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY |
                     AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_DXV,
        AVMEDIA_TYPE_VIDEO,
        "dxv",
        NULL_IF_CONFIG_SMALL("Resolume DXV"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SCREENPRESSO,
        AVMEDIA_TYPE_VIDEO,
        "screenpresso",
        NULL_IF_CONFIG_SMALL("Screenpresso"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_RSCC,
        AVMEDIA_TYPE_VIDEO,
        "rscc",
        NULL_IF_CONFIG_SMALL("innoHeim/Rsupport Screen Capture Codec"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_Y41P,
        AVMEDIA_TYPE_VIDEO,
        "y41p",
        NULL_IF_CONFIG_SMALL("Uncompressed YUV 4:1:1 12-bit"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_AVRP,
        AVMEDIA_TYPE_VIDEO,
        "avrp",
        NULL_IF_CONFIG_SMALL("Avid 1:1 10-bit RGB Packer"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_012V,
        AVMEDIA_TYPE_VIDEO,
        "012v",
        NULL_IF_CONFIG_SMALL("Uncompressed 4:2:2 10-bit"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_AVUI,
        AVMEDIA_TYPE_VIDEO,
        "avui",
        NULL_IF_CONFIG_SMALL("Avid Meridien Uncompressed"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_AYUV,
        AVMEDIA_TYPE_VIDEO,
        "ayuv",
        NULL_IF_CONFIG_SMALL("Uncompressed packed MS 4:4:4:4"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_TARGA_Y216,
        AVMEDIA_TYPE_VIDEO,
        "targa_y216",
        NULL_IF_CONFIG_SMALL("Pinnacle TARGA CineWave YUV16"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_V308,
        AVMEDIA_TYPE_VIDEO,
        "v308",
        NULL_IF_CONFIG_SMALL("Uncompressed packed 4:4:4"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_V408,
        AVMEDIA_TYPE_VIDEO,
        "v408",
        NULL_IF_CONFIG_SMALL("Uncompressed packed QT 4:4:4:4"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_YUV4,
        AVMEDIA_TYPE_VIDEO,
        "yuv4",
        NULL_IF_CONFIG_SMALL("Uncompressed packed 4:2:0"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_AVRN,
        AVMEDIA_TYPE_VIDEO,
        "avrn",
        NULL_IF_CONFIG_SMALL("Avid AVI Codec"),
    
    },
    {
        AV_CODEC_ID_CPIA,
        AVMEDIA_TYPE_VIDEO,
        "cpia",
        NULL_IF_CONFIG_SMALL("CPiA video format"),
    
    },
    {
        AV_CODEC_ID_XFACE,
        AVMEDIA_TYPE_VIDEO,
        "xface",
        NULL_IF_CONFIG_SMALL("X-face image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SNOW,
        AVMEDIA_TYPE_VIDEO,
        "snow",
        NULL_IF_CONFIG_SMALL("Snow"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_SMVJPEG,
        AVMEDIA_TYPE_VIDEO,
        "smvjpeg",
        NULL_IF_CONFIG_SMALL("Sigmatel Motion Video"),
    
    },
    {
        AV_CODEC_ID_APNG,
        AVMEDIA_TYPE_VIDEO,
        "apng",
        NULL_IF_CONFIG_SMALL("APNG (Animated Portable Network Graphics) image"),
        AV_CODEC_PROP_LOSSLESS,
        mt_image_png,
    
    },
    {
        AV_CODEC_ID_DAALA,
        AVMEDIA_TYPE_VIDEO,
        "daala",
        NULL_IF_CONFIG_SMALL("Daala"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_CFHD,
        AVMEDIA_TYPE_VIDEO,
        "cfhd",
        NULL_IF_CONFIG_SMALL("Cineform HD"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TRUEMOTION2RT,
        AVMEDIA_TYPE_VIDEO,
        "truemotion2rt",
        NULL_IF_CONFIG_SMALL("Duck TrueMotion 2.0 Real Time"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_M101,
        AVMEDIA_TYPE_VIDEO,
        "m101",
        NULL_IF_CONFIG_SMALL("Matrox Uncompressed SD"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MAGICYUV,
        AVMEDIA_TYPE_VIDEO,
        "magicyuv",
        NULL_IF_CONFIG_SMALL("MagicYUV video"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_SHEERVIDEO,
        AVMEDIA_TYPE_VIDEO,
        "sheervideo",
        NULL_IF_CONFIG_SMALL("BitJazz SheerVideo"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_YLC,
        AVMEDIA_TYPE_VIDEO,
        "ylc",
        NULL_IF_CONFIG_SMALL("YUY2 Lossless Codec"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PSD,
        AVMEDIA_TYPE_VIDEO,
        "psd",
        NULL_IF_CONFIG_SMALL("Photoshop PSD file"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PIXLET,
        AVMEDIA_TYPE_VIDEO,
        "pixlet",
        NULL_IF_CONFIG_SMALL("Apple Pixlet"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SPEEDHQ,
        AVMEDIA_TYPE_VIDEO,
        "speedhq",
        NULL_IF_CONFIG_SMALL("NewTek SpeedHQ"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_FMVC,
        AVMEDIA_TYPE_VIDEO,
        "fmvc",
        NULL_IF_CONFIG_SMALL("FM Screen Capture Codec"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_SCPR,
        AVMEDIA_TYPE_VIDEO,
        "scpr",
        NULL_IF_CONFIG_SMALL("ScreenPressor"),
        AV_CODEC_PROP_LOSSLESS | AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_CLEARVIDEO,
        AVMEDIA_TYPE_VIDEO,
        "clearvideo",
        NULL_IF_CONFIG_SMALL("Iterated Systems ClearVideo"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_XPM,
        AVMEDIA_TYPE_VIDEO,
        "xpm",
        NULL_IF_CONFIG_SMALL("XPM (X PixMap) image"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
        mt_image_x_xpixmap,
    
    },
    {
        AV_CODEC_ID_AV1,
        AVMEDIA_TYPE_VIDEO,
        "av1",
        NULL_IF_CONFIG_SMALL("Alliance for Open Media AV1"),
        AV_CODEC_PROP_LOSSY,
        0, NULL_IF_CONFIG_SMALL(ff_av1_profiles),
    
    },
    {
        AV_CODEC_ID_BITPACKED,
        AVMEDIA_TYPE_VIDEO,
        "bitpacked",
        NULL_IF_CONFIG_SMALL("Bitpacked"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MSCC,
        AVMEDIA_TYPE_VIDEO,
        "mscc",
        NULL_IF_CONFIG_SMALL("Mandsoft Screen Capture Codec"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_SRGC,
        AVMEDIA_TYPE_VIDEO,
        "srgc",
        NULL_IF_CONFIG_SMALL("Screen Recorder Gold Codec"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_SVG,
        AVMEDIA_TYPE_VIDEO,
        "svg",
        NULL_IF_CONFIG_SMALL("Scalable Vector Graphics"),
        AV_CODEC_PROP_LOSSLESS,
        mt_image_svg_xml,
    
    },
    {
        AV_CODEC_ID_GDV,
        AVMEDIA_TYPE_VIDEO,
        "gdv",
        NULL_IF_CONFIG_SMALL("Gremlin Digital Video"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_FITS,
        AVMEDIA_TYPE_VIDEO,
        "fits",
        NULL_IF_CONFIG_SMALL("FITS (Flexible Image Transport System)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },

    /* various PCM "codecs" */
    {
        AV_CODEC_ID_PCM_S16LE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s16le",
        NULL_IF_CONFIG_SMALL("PCM signed 16-bit little-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S16BE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s16be",
        NULL_IF_CONFIG_SMALL("PCM signed 16-bit big-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_U16LE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_u16le",
        NULL_IF_CONFIG_SMALL("PCM unsigned 16-bit little-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_U16BE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_u16be",
        NULL_IF_CONFIG_SMALL("PCM unsigned 16-bit big-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S8,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s8",
        NULL_IF_CONFIG_SMALL("PCM signed 8-bit"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_U8,
        AVMEDIA_TYPE_AUDIO,
        "pcm_u8",
        NULL_IF_CONFIG_SMALL("PCM unsigned 8-bit"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_MULAW,
        AVMEDIA_TYPE_AUDIO,
        "pcm_mulaw",
        NULL_IF_CONFIG_SMALL("PCM mu-law / G.711 mu-law"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_PCM_ALAW,
        AVMEDIA_TYPE_AUDIO,
        "pcm_alaw",
        NULL_IF_CONFIG_SMALL("PCM A-law / G.711 A-law"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_PCM_S32LE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s32le",
        NULL_IF_CONFIG_SMALL("PCM signed 32-bit little-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S32BE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s32be",
        NULL_IF_CONFIG_SMALL("PCM signed 32-bit big-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_U32LE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_u32le",
        NULL_IF_CONFIG_SMALL("PCM unsigned 32-bit little-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_U32BE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_u32be",
        NULL_IF_CONFIG_SMALL("PCM unsigned 32-bit big-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S24LE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s24le",
        NULL_IF_CONFIG_SMALL("PCM signed 24-bit little-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S24BE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s24be",
        NULL_IF_CONFIG_SMALL("PCM signed 24-bit big-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_U24LE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_u24le",
        NULL_IF_CONFIG_SMALL("PCM unsigned 24-bit little-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_U24BE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_u24be",
        NULL_IF_CONFIG_SMALL("PCM unsigned 24-bit big-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S24DAUD,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s24daud",
        NULL_IF_CONFIG_SMALL("PCM D-Cinema audio signed 24-bit"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_ZORK,
        AVMEDIA_TYPE_AUDIO,
        "pcm_zork",
        NULL_IF_CONFIG_SMALL("PCM Zork"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_PCM_S16LE_PLANAR,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s16le_planar",
        NULL_IF_CONFIG_SMALL("PCM signed 16-bit little-endian planar"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_DVD,
        AVMEDIA_TYPE_AUDIO,
        "pcm_dvd",
        NULL_IF_CONFIG_SMALL("PCM signed 20|24-bit big-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_F32BE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_f32be",
        NULL_IF_CONFIG_SMALL("PCM 32-bit floating point big-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_F32LE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_f32le",
        NULL_IF_CONFIG_SMALL("PCM 32-bit floating point little-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_F64BE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_f64be",
        NULL_IF_CONFIG_SMALL("PCM 64-bit floating point big-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_F64LE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_f64le",
        NULL_IF_CONFIG_SMALL("PCM 64-bit floating point little-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_BLURAY,
        AVMEDIA_TYPE_AUDIO,
        "pcm_bluray",
        NULL_IF_CONFIG_SMALL("PCM signed 16|20|24-bit big-endian for Blu-ray media"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_LXF,
        AVMEDIA_TYPE_AUDIO,
        "pcm_lxf",
        NULL_IF_CONFIG_SMALL("PCM signed 20-bit little-endian planar"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_S302M,
        AVMEDIA_TYPE_AUDIO,
        "s302m",
        NULL_IF_CONFIG_SMALL("SMPTE 302M"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S8_PLANAR,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s8_planar",
        NULL_IF_CONFIG_SMALL("PCM signed 8-bit planar"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S24LE_PLANAR,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s24le_planar",
        NULL_IF_CONFIG_SMALL("PCM signed 24-bit little-endian planar"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S32LE_PLANAR,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s32le_planar",
        NULL_IF_CONFIG_SMALL("PCM signed 32-bit little-endian planar"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S16BE_PLANAR,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s16be_planar",
        NULL_IF_CONFIG_SMALL("PCM signed 16-bit big-endian planar"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S64LE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s64le",
        NULL_IF_CONFIG_SMALL("PCM signed 64-bit little-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_S64BE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_s64be",
        NULL_IF_CONFIG_SMALL("PCM signed 64-bit big-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_F16LE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_f16le",
        NULL_IF_CONFIG_SMALL("PCM 16.8 floating point little-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_PCM_F24LE,
        AVMEDIA_TYPE_AUDIO,
        "pcm_f24le",
        NULL_IF_CONFIG_SMALL("PCM 24.0 floating point little-endian"),
        AV_CODEC_PROP_LOSSLESS,
    
    },

    /* various ADPCM codecs */
    {
        AV_CODEC_ID_ADPCM_IMA_QT,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_qt",
        NULL_IF_CONFIG_SMALL("ADPCM IMA QuickTime"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_WAV,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_wav",
        NULL_IF_CONFIG_SMALL("ADPCM IMA WAV"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_DK3,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_dk3",
        NULL_IF_CONFIG_SMALL("ADPCM IMA Duck DK3"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_DK4,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_dk4",
        NULL_IF_CONFIG_SMALL("ADPCM IMA Duck DK4"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_WS,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_ws",
        NULL_IF_CONFIG_SMALL("ADPCM IMA Westwood"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_SMJPEG,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_smjpeg",
        NULL_IF_CONFIG_SMALL("ADPCM IMA Loki SDL MJPEG"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_MS,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ms",
        NULL_IF_CONFIG_SMALL("ADPCM Microsoft"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_4XM,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_4xm",
        NULL_IF_CONFIG_SMALL("ADPCM 4X Movie"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_XA,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_xa",
        NULL_IF_CONFIG_SMALL("ADPCM CDROM XA"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_ADX,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_adx",
        NULL_IF_CONFIG_SMALL("SEGA CRI ADX ADPCM"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_EA,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ea",
        NULL_IF_CONFIG_SMALL("ADPCM Electronic Arts"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_G726,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_g726",
        NULL_IF_CONFIG_SMALL("G.726 ADPCM"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_CT,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ct",
        NULL_IF_CONFIG_SMALL("ADPCM Creative Technology"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_SWF,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_swf",
        NULL_IF_CONFIG_SMALL("ADPCM Shockwave Flash"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_YAMAHA,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_yamaha",
        NULL_IF_CONFIG_SMALL("ADPCM Yamaha"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_SBPRO_4,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_sbpro_4",
        NULL_IF_CONFIG_SMALL("ADPCM Sound Blaster Pro 4-bit"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_SBPRO_3,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_sbpro_3",
        NULL_IF_CONFIG_SMALL("ADPCM Sound Blaster Pro 2.6-bit"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_SBPRO_2,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_sbpro_2",
        NULL_IF_CONFIG_SMALL("ADPCM Sound Blaster Pro 2-bit"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_THP,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_thp",
        NULL_IF_CONFIG_SMALL("ADPCM Nintendo THP"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_AMV,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_amv",
        NULL_IF_CONFIG_SMALL("ADPCM IMA AMV"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_EA_R1,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ea_r1",
        NULL_IF_CONFIG_SMALL("ADPCM Electronic Arts R1"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_EA_R3,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ea_r3",
        NULL_IF_CONFIG_SMALL("ADPCM Electronic Arts R3"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_EA_R2,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ea_r2",
        NULL_IF_CONFIG_SMALL("ADPCM Electronic Arts R2"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_EA_SEAD,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_ea_sead",
        NULL_IF_CONFIG_SMALL("ADPCM IMA Electronic Arts SEAD"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_EA_EACS,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_ea_eacs",
        NULL_IF_CONFIG_SMALL("ADPCM IMA Electronic Arts EACS"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_EA_XAS,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ea_xas",
        NULL_IF_CONFIG_SMALL("ADPCM Electronic Arts XAS"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_EA_MAXIS_XA,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ea_maxis_xa",
        NULL_IF_CONFIG_SMALL("ADPCM Electronic Arts Maxis CDROM XA"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_ISS,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_iss",
        NULL_IF_CONFIG_SMALL("ADPCM IMA Funcom ISS"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_G722,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_g722",
        NULL_IF_CONFIG_SMALL("G.722 ADPCM"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_APC,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_apc",
        NULL_IF_CONFIG_SMALL("ADPCM IMA CRYO APC"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_VIMA,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_vima",
        NULL_IF_CONFIG_SMALL("LucasArts VIMA audio"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_AFC,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_afc",
        NULL_IF_CONFIG_SMALL("ADPCM Nintendo Gamecube AFC"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_OKI,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_oki",
        NULL_IF_CONFIG_SMALL("ADPCM IMA Dialogic OKI"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_DTK,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_dtk",
        NULL_IF_CONFIG_SMALL("ADPCM Nintendo Gamecube DTK"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_RAD,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_rad",
        NULL_IF_CONFIG_SMALL("ADPCM IMA Radical"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_G726LE,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_g726le",
        NULL_IF_CONFIG_SMALL("G.726 ADPCM little-endian"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_THP_LE,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_thp_le",
        NULL_IF_CONFIG_SMALL("ADPCM Nintendo THP (Little-Endian)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_PSX,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_psx",
        NULL_IF_CONFIG_SMALL("ADPCM Playstation"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_AICA,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_aica",
        NULL_IF_CONFIG_SMALL("ADPCM Yamaha AICA"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_IMA_DAT4,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_ima_dat4",
        NULL_IF_CONFIG_SMALL("ADPCM IMA Eurocom DAT4"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ADPCM_MTAF,
        AVMEDIA_TYPE_AUDIO,
        "adpcm_mtaf",
        NULL_IF_CONFIG_SMALL("ADPCM MTAF"),
        AV_CODEC_PROP_LOSSY,
    
    },

    /* AMR */
    {
        AV_CODEC_ID_AMR_NB,
        AVMEDIA_TYPE_AUDIO,
        "amr_nb",
        NULL_IF_CONFIG_SMALL("AMR-NB (Adaptive Multi-Rate NarrowBand)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_AMR_WB,
        AVMEDIA_TYPE_AUDIO,
        "amr_wb",
        NULL_IF_CONFIG_SMALL("AMR-WB (Adaptive Multi-Rate WideBand)"),
        AV_CODEC_PROP_LOSSY,
    
    },

    /* RealAudio codecs*/
    {
        AV_CODEC_ID_RA_144,
        AVMEDIA_TYPE_AUDIO,
        "ra_144",
        NULL_IF_CONFIG_SMALL("RealAudio 1.0 (14.4K)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_RA_288,
        AVMEDIA_TYPE_AUDIO,
        "ra_288",
        NULL_IF_CONFIG_SMALL("RealAudio 2.0 (28.8K)"),
        AV_CODEC_PROP_LOSSY,
    
    },

    /* various DPCM codecs */
    {
        AV_CODEC_ID_ROQ_DPCM,
        AVMEDIA_TYPE_AUDIO,
        "roq_dpcm",
        NULL_IF_CONFIG_SMALL("DPCM id RoQ"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_INTERPLAY_DPCM,
        AVMEDIA_TYPE_AUDIO,
        "interplay_dpcm",
        NULL_IF_CONFIG_SMALL("DPCM Interplay"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_XAN_DPCM,
        AVMEDIA_TYPE_AUDIO,
        "xan_dpcm",
        NULL_IF_CONFIG_SMALL("DPCM Xan"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SOL_DPCM,
        AVMEDIA_TYPE_AUDIO,
        "sol_dpcm",
        NULL_IF_CONFIG_SMALL("DPCM Sol"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SDX2_DPCM,
        AVMEDIA_TYPE_AUDIO,
        "sdx2_dpcm",
        NULL_IF_CONFIG_SMALL("DPCM Squareroot-Delta-Exact"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_GREMLIN_DPCM,
        AVMEDIA_TYPE_AUDIO,
        "gremlin_dpcm",
        NULL_IF_CONFIG_SMALL("DPCM Gremlin"),
        AV_CODEC_PROP_LOSSY,
    
    },

    /* audio codecs */
    {
        AV_CODEC_ID_MP2,
        AVMEDIA_TYPE_AUDIO,
        "mp2",
        NULL_IF_CONFIG_SMALL("MP2 (MPEG audio layer 2)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MP3,
        AVMEDIA_TYPE_AUDIO,
        "mp3",
        NULL_IF_CONFIG_SMALL("MP3 (MPEG audio layer 3)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_AAC,
        AVMEDIA_TYPE_AUDIO,
        "aac",
        NULL_IF_CONFIG_SMALL("AAC (Advanced Audio Coding)"),
        AV_CODEC_PROP_LOSSY,
        0, NULL_IF_CONFIG_SMALL(ff_aac_profiles),
    
    },
    {
        AV_CODEC_ID_AC3,
        AVMEDIA_TYPE_AUDIO,
        "ac3",
        NULL_IF_CONFIG_SMALL("ATSC A/52A (AC-3)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_DTS,
        AVMEDIA_TYPE_AUDIO,
        "dts",
        NULL_IF_CONFIG_SMALL("DCA (DTS Coherent Acoustics)"),
        AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_LOSSLESS,
        0, NULL_IF_CONFIG_SMALL(ff_dca_profiles),
    
    },
    {
        AV_CODEC_ID_VORBIS,
        AVMEDIA_TYPE_AUDIO,
        "vorbis",
        NULL_IF_CONFIG_SMALL("Vorbis"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_DVAUDIO,
        AVMEDIA_TYPE_AUDIO,
        "dvaudio",
        NULL_IF_CONFIG_SMALL("DV audio"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_WMAV1,
        AVMEDIA_TYPE_AUDIO,
        "wmav1",
        NULL_IF_CONFIG_SMALL("Windows Media Audio 1"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_WMAV2,
        AVMEDIA_TYPE_AUDIO,
        "wmav2",
        NULL_IF_CONFIG_SMALL("Windows Media Audio 2"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MACE3,
        AVMEDIA_TYPE_AUDIO,
        "mace3",
        NULL_IF_CONFIG_SMALL("MACE (Macintosh Audio Compression/Expansion) 3:1"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MACE6,
        AVMEDIA_TYPE_AUDIO,
        "mace6",
        NULL_IF_CONFIG_SMALL("MACE (Macintosh Audio Compression/Expansion) 6:1"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_VMDAUDIO,
        AVMEDIA_TYPE_AUDIO,
        "vmdaudio",
        NULL_IF_CONFIG_SMALL("Sierra VMD audio"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_FLAC,
        AVMEDIA_TYPE_AUDIO,
        "flac",
        NULL_IF_CONFIG_SMALL("FLAC (Free Lossless Audio Codec)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MP3ADU,
        AVMEDIA_TYPE_AUDIO,
        "mp3adu",
        NULL_IF_CONFIG_SMALL("ADU (Application Data Unit) MP3 (MPEG audio layer 3)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MP3ON4,
        AVMEDIA_TYPE_AUDIO,
        "mp3on4",
        NULL_IF_CONFIG_SMALL("MP3onMP4"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SHORTEN,
        AVMEDIA_TYPE_AUDIO,
        "shorten",
        NULL_IF_CONFIG_SMALL("Shorten"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_ALAC,
        AVMEDIA_TYPE_AUDIO,
        "alac",
        NULL_IF_CONFIG_SMALL("ALAC (Apple Lossless Audio Codec)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_WESTWOOD_SND1,
        AVMEDIA_TYPE_AUDIO,
        "westwood_snd1",
        NULL_IF_CONFIG_SMALL("Westwood Audio (SND1)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_GSM,
        AVMEDIA_TYPE_AUDIO,
        "gsm",
        NULL_IF_CONFIG_SMALL("GSM"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_QDM2,
        AVMEDIA_TYPE_AUDIO,
        "qdm2",
        NULL_IF_CONFIG_SMALL("QDesign Music Codec 2"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_COOK,
        AVMEDIA_TYPE_AUDIO,
        "cook",
        NULL_IF_CONFIG_SMALL("Cook / Cooker / Gecko (RealAudio G2)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TRUESPEECH,
        AVMEDIA_TYPE_AUDIO,
        "truespeech",
        NULL_IF_CONFIG_SMALL("DSP Group TrueSpeech"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TTA,
        AVMEDIA_TYPE_AUDIO,
        "tta",
        NULL_IF_CONFIG_SMALL("TTA (True Audio)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_SMACKAUDIO,
        AVMEDIA_TYPE_AUDIO,
        "smackaudio",
        NULL_IF_CONFIG_SMALL("Smacker audio"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_QCELP,
        AVMEDIA_TYPE_AUDIO,
        "qcelp",
        NULL_IF_CONFIG_SMALL("QCELP / PureVoice"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_WAVPACK,
        AVMEDIA_TYPE_AUDIO,
        "wavpack",
        NULL_IF_CONFIG_SMALL("WavPack"),
        AV_CODEC_PROP_INTRA_ONLY |
                     AV_CODEC_PROP_LOSSY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_DSICINAUDIO,
        AVMEDIA_TYPE_AUDIO,
        "dsicinaudio",
        NULL_IF_CONFIG_SMALL("Delphine Software International CIN audio"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_IMC,
        AVMEDIA_TYPE_AUDIO,
        "imc",
        NULL_IF_CONFIG_SMALL("IMC (Intel Music Coder)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MUSEPACK7,
        AVMEDIA_TYPE_AUDIO,
        "musepack7",
        NULL_IF_CONFIG_SMALL("Musepack SV7"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MLP,
        AVMEDIA_TYPE_AUDIO,
        "mlp",
        NULL_IF_CONFIG_SMALL("MLP (Meridian Lossless Packing)"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_GSM_MS,
        AVMEDIA_TYPE_AUDIO,
        "gsm_ms",
        NULL_IF_CONFIG_SMALL("GSM Microsoft variant"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ATRAC3,
        AVMEDIA_TYPE_AUDIO,
        "atrac3",
        NULL_IF_CONFIG_SMALL("ATRAC3 (Adaptive TRansform Acoustic Coding 3)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_APE,
        AVMEDIA_TYPE_AUDIO,
        "ape",
        NULL_IF_CONFIG_SMALL("Monkey's Audio"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_NELLYMOSER,
        AVMEDIA_TYPE_AUDIO,
        "nellymoser",
        NULL_IF_CONFIG_SMALL("Nellymoser Asao"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MUSEPACK8,
        AVMEDIA_TYPE_AUDIO,
        "musepack8",
        NULL_IF_CONFIG_SMALL("Musepack SV8"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SPEEX,
        AVMEDIA_TYPE_AUDIO,
        "speex",
        NULL_IF_CONFIG_SMALL("Speex"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_WMAVOICE,
        AVMEDIA_TYPE_AUDIO,
        "wmavoice",
        NULL_IF_CONFIG_SMALL("Windows Media Audio Voice"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_WMAPRO,
        AVMEDIA_TYPE_AUDIO,
        "wmapro",
        NULL_IF_CONFIG_SMALL("Windows Media Audio 9 Professional"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_WMALOSSLESS,
        AVMEDIA_TYPE_AUDIO,
        "wmalossless",
        NULL_IF_CONFIG_SMALL("Windows Media Audio Lossless"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_ATRAC3P,
        AVMEDIA_TYPE_AUDIO,
        "atrac3p",
        NULL_IF_CONFIG_SMALL("ATRAC3+ (Adaptive TRansform Acoustic Coding 3+)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_EAC3,
        AVMEDIA_TYPE_AUDIO,
        "eac3",
        NULL_IF_CONFIG_SMALL("ATSC A/52B (AC-3, E-AC-3)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SIPR,
        AVMEDIA_TYPE_AUDIO,
        "sipr",
        NULL_IF_CONFIG_SMALL("RealAudio SIPR / ACELP.NET"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_MP1,
        AVMEDIA_TYPE_AUDIO,
        "mp1",
        NULL_IF_CONFIG_SMALL("MP1 (MPEG audio layer 1)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TWINVQ,
        AVMEDIA_TYPE_AUDIO,
        "twinvq",
        NULL_IF_CONFIG_SMALL("VQF TwinVQ"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TRUEHD,
        AVMEDIA_TYPE_AUDIO,
        "truehd",
        NULL_IF_CONFIG_SMALL("TrueHD"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_MP4ALS,
        AVMEDIA_TYPE_AUDIO,
        "mp4als",
        NULL_IF_CONFIG_SMALL("MPEG-4 Audio Lossless Coding (ALS)"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_ATRAC1,
        AVMEDIA_TYPE_AUDIO,
        "atrac1",
        NULL_IF_CONFIG_SMALL("ATRAC1 (Adaptive TRansform Acoustic Coding)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_BINKAUDIO_RDFT,
        AVMEDIA_TYPE_AUDIO,
        "binkaudio_rdft",
        NULL_IF_CONFIG_SMALL("Bink Audio (RDFT)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_BINKAUDIO_DCT,
        AVMEDIA_TYPE_AUDIO,
        "binkaudio_dct",
        NULL_IF_CONFIG_SMALL("Bink Audio (DCT)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_AAC_LATM,
        AVMEDIA_TYPE_AUDIO,
        "aac_latm",
        NULL_IF_CONFIG_SMALL("AAC LATM (Advanced Audio Coding LATM syntax)"),
        AV_CODEC_PROP_LOSSY,
        0, NULL_IF_CONFIG_SMALL(ff_aac_profiles),
    
    },
    {
        AV_CODEC_ID_QDMC,
        AVMEDIA_TYPE_AUDIO,
        "qdmc",
        NULL_IF_CONFIG_SMALL("QDesign Music"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_CELT,
        AVMEDIA_TYPE_AUDIO,
        "celt",
        NULL_IF_CONFIG_SMALL("Constrained Energy Lapped Transform (CELT)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_G723_1,
        AVMEDIA_TYPE_AUDIO,
        "g723_1",
        NULL_IF_CONFIG_SMALL("G.723.1"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_G729,
        AVMEDIA_TYPE_AUDIO,
        "g729",
        NULL_IF_CONFIG_SMALL("G.729"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_8SVX_EXP,
        AVMEDIA_TYPE_AUDIO,
        "8svx_exp",
        NULL_IF_CONFIG_SMALL("8SVX exponential"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_8SVX_FIB,
        AVMEDIA_TYPE_AUDIO,
        "8svx_fib",
        NULL_IF_CONFIG_SMALL("8SVX fibonacci"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_BMV_AUDIO,
        AVMEDIA_TYPE_AUDIO,
        "bmv_audio",
        NULL_IF_CONFIG_SMALL("Discworld II BMV audio"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_RALF,
        AVMEDIA_TYPE_AUDIO,
        "ralf",
        NULL_IF_CONFIG_SMALL("RealAudio Lossless"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_IAC,
        AVMEDIA_TYPE_AUDIO,
        "iac",
        NULL_IF_CONFIG_SMALL("IAC (Indeo Audio Coder)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ILBC,
        AVMEDIA_TYPE_AUDIO,
        "ilbc",
        NULL_IF_CONFIG_SMALL("iLBC (Internet Low Bitrate Codec)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_OPUS,
        AVMEDIA_TYPE_AUDIO,
        "opus",
        NULL_IF_CONFIG_SMALL("Opus (Opus Interactive Audio Codec)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_COMFORT_NOISE,
        AVMEDIA_TYPE_AUDIO,
        "comfortnoise",
        NULL_IF_CONFIG_SMALL("RFC 3389 Comfort Noise"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_TAK,
        AVMEDIA_TYPE_AUDIO,
        "tak",
        NULL_IF_CONFIG_SMALL("TAK (Tom's lossless Audio Kompressor)"),
        AV_CODEC_PROP_INTRA_ONLY | AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_METASOUND,
        AVMEDIA_TYPE_AUDIO,
        "metasound",
        NULL_IF_CONFIG_SMALL("Voxware MetaSound"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_PAF_AUDIO,
        AVMEDIA_TYPE_AUDIO,
        "paf_audio",
        NULL_IF_CONFIG_SMALL("Amazing Studio Packed Animation File Audio"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_ON2AVC,
        AVMEDIA_TYPE_AUDIO,
        "avc",
        NULL_IF_CONFIG_SMALL("On2 Audio for Video Codec"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_DSS_SP,
        AVMEDIA_TYPE_AUDIO,
        "dss_sp",
        NULL_IF_CONFIG_SMALL("Digital Speech Standard - Standard Play mode (DSS SP)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_CODEC2,
        AVMEDIA_TYPE_AUDIO,
        "codec2",
        NULL_IF_CONFIG_SMALL("codec2 (very low bitrate speech codec)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_FFWAVESYNTH,
        AVMEDIA_TYPE_AUDIO,
        "wavesynth",
        NULL_IF_CONFIG_SMALL("Wave synthesis pseudo-codec"),
    
    },
    {
        AV_CODEC_ID_SONIC,
        AVMEDIA_TYPE_AUDIO,
        "sonic",
        NULL_IF_CONFIG_SMALL("Sonic"),
    
    },
    {
        AV_CODEC_ID_SONIC_LS,
        AVMEDIA_TYPE_AUDIO,
        "sonicls",
        NULL_IF_CONFIG_SMALL("Sonic lossless"),
    
    },
    {
        AV_CODEC_ID_EVRC,
        AVMEDIA_TYPE_AUDIO,
        "evrc",
        NULL_IF_CONFIG_SMALL("EVRC (Enhanced Variable Rate Codec)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SMV,
        AVMEDIA_TYPE_AUDIO,
        "smv",
        NULL_IF_CONFIG_SMALL("SMV (Selectable Mode Vocoder)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_DSD_LSBF,
        AVMEDIA_TYPE_AUDIO,
        "dsd_lsbf",
        NULL_IF_CONFIG_SMALL("DSD (Direct Stream Digital), least significant bit first"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_DSD_MSBF,
        AVMEDIA_TYPE_AUDIO,
        "dsd_msbf",
        NULL_IF_CONFIG_SMALL("DSD (Direct Stream Digital), most significant bit first"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_DSD_LSBF_PLANAR,
        AVMEDIA_TYPE_AUDIO,
        "dsd_lsbf_planar",
        NULL_IF_CONFIG_SMALL("DSD (Direct Stream Digital), least significant bit first, planar"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_DSD_MSBF_PLANAR,
        AVMEDIA_TYPE_AUDIO,
        "dsd_msbf_planar",
        NULL_IF_CONFIG_SMALL("DSD (Direct Stream Digital), most significant bit first, planar"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_4GV,
        AVMEDIA_TYPE_AUDIO,
        "4gv",
        NULL_IF_CONFIG_SMALL("4GV (Fourth Generation Vocoder)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_INTERPLAY_ACM,
        AVMEDIA_TYPE_AUDIO,
        "interplayacm",
        NULL_IF_CONFIG_SMALL("Interplay ACM"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_XMA1,
        AVMEDIA_TYPE_AUDIO,
        "xma1",
        NULL_IF_CONFIG_SMALL("Xbox Media Audio 1"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_XMA2,
        AVMEDIA_TYPE_AUDIO,
        "xma2",
        NULL_IF_CONFIG_SMALL("Xbox Media Audio 2"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_DST,
        AVMEDIA_TYPE_AUDIO,
        "dst",
        NULL_IF_CONFIG_SMALL("DST (Direct Stream Transfer)"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_ATRAC3AL,
        AVMEDIA_TYPE_AUDIO,
        "atrac3al",
        NULL_IF_CONFIG_SMALL("ATRAC3 AL (Adaptive TRansform Acoustic Coding 3 Advanced Lossless)"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_ATRAC3PAL,
        AVMEDIA_TYPE_AUDIO,
        "atrac3pal",
        NULL_IF_CONFIG_SMALL("ATRAC3+ AL (Adaptive TRansform Acoustic Coding 3+ Advanced Lossless)"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
    {
        AV_CODEC_ID_DOLBY_E,
        AVMEDIA_TYPE_AUDIO,
        "dolby_e",
        NULL_IF_CONFIG_SMALL("Dolby E"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_APTX,
        AVMEDIA_TYPE_AUDIO,
        "aptx",
        NULL_IF_CONFIG_SMALL("aptX (Audio Processing Technology for Bluetooth)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_APTX_HD,
        AVMEDIA_TYPE_AUDIO,
        "aptx_hd",
        NULL_IF_CONFIG_SMALL("aptX HD (Audio Processing Technology for Bluetooth)"),
        AV_CODEC_PROP_LOSSY,
    
    },
    {
        AV_CODEC_ID_SBC,
        AVMEDIA_TYPE_AUDIO,
        "sbc",
        NULL_IF_CONFIG_SMALL("SBC (low-complexity subband codec)"),
        AV_CODEC_PROP_LOSSY,
    
    },

    /* subtitle codecs */
    {
        AV_CODEC_ID_DVD_SUBTITLE,
        AVMEDIA_TYPE_SUBTITLE,
        "dvd_subtitle",
        NULL_IF_CONFIG_SMALL("DVD subtitles"),
        AV_CODEC_PROP_BITMAP_SUB,
    
    },
    {
        AV_CODEC_ID_DVB_SUBTITLE,
        AVMEDIA_TYPE_SUBTITLE,
        "dvb_subtitle",
        NULL_IF_CONFIG_SMALL("DVB subtitles"),
        AV_CODEC_PROP_BITMAP_SUB,
    
    },
    {
        AV_CODEC_ID_TEXT,
        AVMEDIA_TYPE_SUBTITLE,
        "text",
        NULL_IF_CONFIG_SMALL("raw UTF-8 text"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_XSUB,
        AVMEDIA_TYPE_SUBTITLE,
        "xsub",
        NULL_IF_CONFIG_SMALL("XSUB"),
        AV_CODEC_PROP_BITMAP_SUB,
    
    },
    {
        AV_CODEC_ID_SSA,
        AVMEDIA_TYPE_SUBTITLE,
        "ssa",
        NULL_IF_CONFIG_SMALL("SSA (SubStation Alpha) subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_MOV_TEXT,
        AVMEDIA_TYPE_SUBTITLE,
        "mov_text",
        NULL_IF_CONFIG_SMALL("MOV text"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_HDMV_PGS_SUBTITLE,
        AVMEDIA_TYPE_SUBTITLE,
        "hdmv_pgs_subtitle",
        NULL_IF_CONFIG_SMALL("HDMV Presentation Graphic Stream subtitles"),
        AV_CODEC_PROP_BITMAP_SUB,
    
    },
    {
        AV_CODEC_ID_DVB_TELETEXT,
        AVMEDIA_TYPE_SUBTITLE,
        "dvb_teletext",
        NULL_IF_CONFIG_SMALL("DVB teletext"),
    
    },
    {
        AV_CODEC_ID_SRT,
        AVMEDIA_TYPE_SUBTITLE,
        "srt",
        NULL_IF_CONFIG_SMALL("SubRip subtitle with embedded timing"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_MICRODVD,
        AVMEDIA_TYPE_SUBTITLE,
        "microdvd",
        NULL_IF_CONFIG_SMALL("MicroDVD subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_EIA_608,
        AVMEDIA_TYPE_SUBTITLE,
        "eia_608",
        NULL_IF_CONFIG_SMALL("EIA-608 closed captions"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_JACOSUB,
        AVMEDIA_TYPE_SUBTITLE,
        "jacosub",
        NULL_IF_CONFIG_SMALL("JACOsub subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_SAMI,
        AVMEDIA_TYPE_SUBTITLE,
        "sami",
        NULL_IF_CONFIG_SMALL("SAMI subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_REALTEXT,
        AVMEDIA_TYPE_SUBTITLE,
        "realtext",
        NULL_IF_CONFIG_SMALL("RealText subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_STL,
        AVMEDIA_TYPE_SUBTITLE,
        "stl",
        NULL_IF_CONFIG_SMALL("Spruce subtitle format"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_SUBVIEWER1,
        AVMEDIA_TYPE_SUBTITLE,
        "subviewer1",
        NULL_IF_CONFIG_SMALL("SubViewer v1 subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_SUBVIEWER,
        AVMEDIA_TYPE_SUBTITLE,
        "subviewer",
        NULL_IF_CONFIG_SMALL("SubViewer subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_SUBRIP,
        AVMEDIA_TYPE_SUBTITLE,
        "subrip",
        NULL_IF_CONFIG_SMALL("SubRip subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_WEBVTT,
        AVMEDIA_TYPE_SUBTITLE,
        "webvtt",
        NULL_IF_CONFIG_SMALL("WebVTT subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_MPL2,
        AVMEDIA_TYPE_SUBTITLE,
        "mpl2",
        NULL_IF_CONFIG_SMALL("MPL2 subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_VPLAYER,
        AVMEDIA_TYPE_SUBTITLE,
        "vplayer",
        NULL_IF_CONFIG_SMALL("VPlayer subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_PJS,
        AVMEDIA_TYPE_SUBTITLE,
        "pjs",
        NULL_IF_CONFIG_SMALL("PJS (Phoenix Japanimation Society) subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_ASS,
        AVMEDIA_TYPE_SUBTITLE,
        "ass",
        NULL_IF_CONFIG_SMALL("ASS (Advanced SSA) subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },
    {
        AV_CODEC_ID_HDMV_TEXT_SUBTITLE,
        AVMEDIA_TYPE_SUBTITLE,
        "hdmv_text_subtitle",
        NULL_IF_CONFIG_SMALL("HDMV Text subtitle"),
        AV_CODEC_PROP_TEXT_SUB,
    
    },

    /* other kind of codecs and pseudo-codecs */
    {
        AV_CODEC_ID_TTF,
        AVMEDIA_TYPE_DATA,
        "ttf",
        NULL_IF_CONFIG_SMALL("TrueType font"),
        0, mt_application_x_truetype_font,
    
    },
    {
        AV_CODEC_ID_SCTE_35,
        AVMEDIA_TYPE_DATA,
        "scte_35",
        NULL_IF_CONFIG_SMALL("SCTE 35 Message Queue"),
    
    },
    {
        AV_CODEC_ID_BINTEXT,
        AVMEDIA_TYPE_VIDEO,
        "bintext",
        NULL_IF_CONFIG_SMALL("Binary text"),
        AV_CODEC_PROP_INTRA_ONLY,
    
    },
    {
        AV_CODEC_ID_XBIN,
        AVMEDIA_TYPE_VIDEO,
        "xbin",
        NULL_IF_CONFIG_SMALL("eXtended BINary text"),
        AV_CODEC_PROP_INTRA_ONLY,
    
    },
    {
        AV_CODEC_ID_IDF,
        AVMEDIA_TYPE_VIDEO,
        "idf",
        NULL_IF_CONFIG_SMALL("iCEDraw text"),
        AV_CODEC_PROP_INTRA_ONLY,
    
    },
    {
        AV_CODEC_ID_OTF,
        AVMEDIA_TYPE_DATA,
        "otf",
        NULL_IF_CONFIG_SMALL("OpenType font"),
        0, mt_application_vnd_ms_opentype,
    
    },
    {
        AV_CODEC_ID_SMPTE_KLV,
        AVMEDIA_TYPE_DATA,
        "klv",
        NULL_IF_CONFIG_SMALL("SMPTE 336M Key-Length-Value (KLV) metadata"),
    
    },
    {
        AV_CODEC_ID_DVD_NAV,
        AVMEDIA_TYPE_DATA,
        "dvd_nav_packet",
        NULL_IF_CONFIG_SMALL("DVD Nav packet"),
    
    },
    {
        AV_CODEC_ID_TIMED_ID3,
        AVMEDIA_TYPE_DATA,
        "timed_id3",
        NULL_IF_CONFIG_SMALL("timed ID3 metadata"),
    
    },
    {
        AV_CODEC_ID_BIN_DATA,
        AVMEDIA_TYPE_DATA,
        "bin_data",
        NULL_IF_CONFIG_SMALL("binary data"),
        0, mt_application_octet_stream,
    
    },
    {
        AV_CODEC_ID_WRAPPED_AVFRAME,
        AVMEDIA_TYPE_VIDEO,
        "wrapped_avframe",
        NULL_IF_CONFIG_SMALL("AVFrame to AVPacket passthrough"),
        AV_CODEC_PROP_LOSSLESS,
    
    },
};

static int descriptor_compare(const void *key, const void *member)
{
    enum AVCodecID id = *(const enum AVCodecID *) key;
    const AVCodecDescriptor *desc = member;

    return id - desc->id;
}

const AVCodecDescriptor *avcodec_descriptor_get(enum AVCodecID id)
{
    return bsearch(&id, codec_descriptors, FF_ARRAY_ELEMS(codec_descriptors),
                   sizeof(codec_descriptors[0]), descriptor_compare);
}

const AVCodecDescriptor *avcodec_descriptor_next(const AVCodecDescriptor *prev)
{
    if (!prev)
        return &codec_descriptors[0];
    if (prev - codec_descriptors < FF_ARRAY_ELEMS(codec_descriptors) - 1)
        return prev + 1;
    return NULL;
}

const AVCodecDescriptor *avcodec_descriptor_get_by_name(const char *name)
{
    const AVCodecDescriptor *desc = NULL;

    while ((desc = avcodec_descriptor_next(desc)))
        if (!strcmp(desc->name, name))
            return desc;
    return NULL;
}

enum AVMediaType avcodec_get_type(enum AVCodecID codec_id)
{
    const AVCodecDescriptor *desc = avcodec_descriptor_get(codec_id);
    return desc ? desc->type : AVMEDIA_TYPE_UNKNOWN;
}
