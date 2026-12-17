#include "2BPP-4Color-Planar2.h"

#include "pcx_rle.h"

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


uint8_t *pcx_write_2bpp_planar2(const uint8_t *pixels, int width, int height,
                         const uint8_t palette[12], int *outSize)
{
    if (!pixels || !palette || !outSize || width < 1 || height < 1)
        return NULL;

    //### BitsPerPixel / Colors / PCX BitsPerPixel / Planes - Calculations 1/2: Scanline ###
    // Real BitsPerPixel -> bytes per scanline (even, per Spec). Geometry table: COMPANION.md, section 1.
    int bpl = (width + 7) / 8;
    if (bpl & 1)
        bpl++;                /* Spec: BytesPerLine MUST be even */
    int lineBytes = bpl * PLANES;

    *outSize = 0;

    size_t capacity = PCX_HEADER_SIZE +
                      (size_t)height * (2u + 2u * (size_t)lineBytes) + 8u;
    uint8_t *out = new unsigned char[capacity];
    if (!out)
        return NULL;
    memset(out, 0, capacity);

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

    uint8_t *planes = new unsigned char[(size_t)lineBytes];
    uint8_t *line = new unsigned char[2u * (size_t)lineBytes + 2u];
    if (!planes || !line) {
        delete[] out;
        delete[] planes;
        delete[] line;
        return NULL;
    }

    uint8_t *p = out + PCX_HEADER_SIZE;
    //### BitsPerPixel / Colors / PCX BitsPerPixel / Planes - Calculations 2/2: Normalize ###
    // The linear pixel row is reshaped into the PCX layout here (packed bits or planes).
    // RLE comes after - never mixed in. This is where the geometry of the format lives.
    for (int y = 0; y < height; y++) {
        const uint8_t *row = pixels + (size_t)y * (size_t)width;
        pack_plane(row, width, planes, bpl, 0);
        pack_plane(row, width, planes + bpl, bpl, 1);
        int n = rle_line(planes, lineBytes, line);
        memcpy(p, line, (size_t)n);
        p += n;
    }

    delete[] planes;
    delete[] line;
    *outSize = (int)(p - out);
    return out;
}


int pcx_read_2bpp_planar2(const uint8_t *file, int fileSize,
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
    uint8_t *line = new unsigned char[(size_t)lineBytes];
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

    delete[] line;
    return result;
}
