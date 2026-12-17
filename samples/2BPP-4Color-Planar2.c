#include "2BPP-4Color-Planar2.h"

#include <stdlib.h>
#include <string.h>

#define PCX_HEADER_SIZE 128
#define PLANES 2

static void put16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFF);
    p[1] = (uint8_t)(v >> 8);
}

static uint16_t get16(const uint8_t *p)
{
    return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}

/* Packs one 1-bit plane MSB first: pixel 0 -> bit 7. */
static void pack_plane(const uint8_t *row, int width, uint8_t *plane,
                       int count, int bitIndex)
{
    memset(plane, 0, (size_t)count);
    for (int x = 0; x < width; x++)
        plane[x >> 3] |= (uint8_t)(((row[x] >> bitIndex) & 1) << (7 - (x & 7)));
}

/* Scanline RLE encoding -- IDENTICAL in every sample, always.
 * The geometries differ only in the normalization of the scanline
 * (packed vs. planes) before packing / after unpacking. Never the RLE. */
static int rle_line(const uint8_t *src, int n, uint8_t *dst)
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

static int bytes_per_line(int width)
{
    int bpl = (width + 7) / 8;
    if (bpl & 1)
        bpl++;                /* Spec: BytesPerLine MUST be even */
    return bpl;
}

uint8_t *pcx_write_1bp2p(const uint8_t *pixels, int width, int height,
                         const uint8_t palette[12], int *outSize)
{
    if (!pixels || !palette || !outSize || width < 1 || height < 1)
        return NULL;

    int bpl = bytes_per_line(width);
    int lineBytes = bpl * PLANES;

    *outSize = 0;

    size_t capacity = PCX_HEADER_SIZE +
                      (size_t)height * (2u + 2u * (size_t)lineBytes) + 8u;
    uint8_t *out = (uint8_t *)calloc(1, capacity);
    if (!out)
        return NULL;

    uint8_t *h = out;
    h[0] = 0x0A;
    h[1] = 5;
    h[2] = 1;
    h[3] = 1;                                 /* 1 bit per pixel per plane */
    put16(h + 4, 0);
    put16(h + 6, 0);
    put16(h + 8, (uint16_t)(width - 1));
    put16(h + 10, (uint16_t)(height - 1));
    put16(h + 12, 72);
    put16(h + 14, 72);
    memcpy(h + 16, palette, 12);              /* Colors 0-3; 4-15 stay 0 */
    h[65] = PLANES;
    put16(h + 66, (uint16_t)bpl);
    put16(h + 68, 1);

    uint8_t *planes = (uint8_t *)malloc((size_t)lineBytes);
    uint8_t *line = (uint8_t *)malloc(2u * (size_t)lineBytes + 2u);
    if (!planes || !line) {
        free(out);
        free(planes);
        free(line);
        return NULL;
    }

    uint8_t *p = out + PCX_HEADER_SIZE;
    for (int y = 0; y < height; y++) {
        const uint8_t *row = pixels + (size_t)y * (size_t)width;
        pack_plane(row, width, planes, bpl, 0);
        pack_plane(row, width, planes + bpl, bpl, 1);
        int n = rle_line(planes, lineBytes, line);
        memcpy(p, line, (size_t)n);
        p += n;
    }

    free(planes);
    free(line);
    *outSize = (int)(p - out);
    return out;
}

/* Scanline RLE decoding -- IDENTICAL in every sample, always.
 * Same law: geometry lives in the normalization, never in the RLE. */
static int rle_read_line(const uint8_t *src, int srcSize, int *pos,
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

int pcx_read_1bp2p(const uint8_t *file, int fileSize,
                   uint8_t *pixels, int width, int height,
                   uint8_t palette[12])
{
    if (!file || !pixels || !palette || fileSize < PCX_HEADER_SIZE)
        return -1;
    if (file[0] != 0x0A || file[2] != 1 || file[3] != 1 || file[65] != PLANES)
        return -1;

    memcpy(palette, file + 16, 12);

    int bpl = get16(file + 66);
    int imgWidth = get16(file + 8) - get16(file + 4) + 1;
    int imgHeight = get16(file + 10) - get16(file + 6) + 1;
    if (imgWidth != width || imgHeight != height ||
        bpl < (width + 7) / 8 || bpl & 1)
        return -1;

    int lineBytes = bpl * PLANES;
    uint8_t *line = (uint8_t *)malloc((size_t)lineBytes);
    if (!line)
        return -1;

    int pos = PCX_HEADER_SIZE;
    int result = 0;
    for (int y = 0; y < height && result == 0; y++) {
        result = rle_read_line(file, fileSize, &pos, line, lineBytes);
        if (result == 0) {
            const uint8_t *l0 = line;
            const uint8_t *l1 = line + bpl;
            uint8_t *row = pixels + (size_t)y * (size_t)width;
            for (int x = 0; x < width; x++) {
                uint8_t b0 = (uint8_t)((l0[x >> 3] >> (7 - (x & 7))) & 1);
                uint8_t b1 = (uint8_t)((l1[x >> 3] >> (7 - (x & 7))) & 1);
                row[x] = (uint8_t)(b0 | (b1 << 1));
            }
        }
    }

    free(line);
    return result;
}
