#ifndef BITMAPS_S3TC_S3TC_H
#define BITMAPS_S3TC_S3TC_H

#include <stddef.h>

namespace HaloS3TC
{
struct S3TC_COLOR
{
    union
    {
        struct { unsigned char blue, green, red, alpha; };
        unsigned char rgba[4];
    };
};

struct S3TCBlockRGB
{
    unsigned short rgb0;
    unsigned short rgb1;
    unsigned long pixbm;
};

struct S3TCBlockAlpha3
{
    unsigned char alpha0;
    unsigned char alpha1;
    unsigned char alphabm[6];
    S3TCBlockRGB rgb;
};

// DXT3's explicit alpha: four rows of four four-bit values, followed by RGB.
struct S3TCBlockAlpha4
{
    unsigned short alphabm[4];
    S3TCBlockRGB rgb;
};

typedef char s3tc_color_size[(sizeof(S3TC_COLOR) == 4) ? 1 : -1];
#if !defined(_WIN64) && !defined(__LP64__)
typedef char s3tc_rgb_size[(sizeof(S3TCBlockRGB) == 8) ? 1 : -1];
typedef char s3tc_alpha3_size[(sizeof(S3TCBlockAlpha3) == 16) ? 1 : -1];
typedef char s3tc_alpha3_rgb_offset[(offsetof(S3TCBlockAlpha3, rgb) == 8) ? 1 : -1];
#endif

void DecodeBlockRGB__single_pixel(const S3TCBlockRGB *pblockSrc, S3TC_COLOR *colorDst,
    short u, short v, bool block_dxt1);
void DecodeBlockAlpha3__single_pixel(const S3TCBlockAlpha3 *pblockSrc_raw, S3TC_COLOR *colorDst, short u, short v);
long decode_xenon_dxt5a_block_single_pixel(unsigned char *const dxt5a_block, long x, long y);
}

#endif // BITMAPS_S3TC_S3TC_H
