/* pcx_rle.c -- THE one scanline RLE for every geometry in samples/.
 *
 * DNRY -- "Do Not Repeat Yourself" (Dino): very specific code that
 * must not be maintained twice lives here, exactly once.
 * Scanline RLE encoding is ALWAYS identical for every PCX geometry.
 * The geometries differ only in the normalization of the scanline
 * (packed vs. planes) before packing / after unpacking. Never the RLE.
 */

#include "pcx_rle.h"

#include <string.h>

int rle_line(const uint8_t *src, int n, uint8_t *dst)
{
    int i = 0, o = 0;
    while (i < n) {
        uint8_t v = src[i];
        int run = 1;
        while (i + run < n && src[i + run] == v && run < 63)
            run++;
        if (run > 1 || (v & 0xC0) == 0xC0) {
            dst[o++] = (uint8_t)(0xC0 | run);
            dst[o++] = v;
        } else {
            dst[o++] = v;
        }
        i += run;
    }
    return o;
}

int rle_read_line(const uint8_t *src, int srcSize, int *pos,
                         uint8_t *dst, int bytesPerLine)
{
    int i = 0;
    while (i < bytesPerLine) {
        if (*pos >= srcSize)
            return -1;
        uint8_t b = src[(*pos)++];
        if ((b & 0xC0) == 0xC0) {
            int count = b & 0x3F;
            if (*pos >= srcSize || i + count > bytesPerLine)
                return -1;
            uint8_t v = src[(*pos)++];
            memset(dst + i, v, (size_t)count);
            i += count;
        } else {
            dst[i++] = b;
        }
    }
    return 0;
}
