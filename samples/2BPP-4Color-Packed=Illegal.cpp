/* 2BPP-4Color-Packed=Illegal.c -- NEGATIVE example!
 *
 * WARNING: PCX 2 BitsPerPixel x 1 Plane (packed) is legal on paper,
 * but in practice NO program ever read it.
 * Exactly ONE exception is documented: a DOS paint editor, and only
 * through an accident of its first drafts.
 *
 * This file was created automatically (generated) and is
 * MORE EXAMPLE THAN PRODUCTIVE CODE. It is the learning piece
 * of the PCX Companion: HOW NOT TO DO IT.
 * For recognizing it in the wild, not for imitation.
 * See COMPANION.md, section 1 ("The 4-color truth").
 * The CORRECT 2-bpp form (real 4 colors): 2BPP-4Color-Planar2.cpp
 */

#include "2BPP-4Color-Packed=Illegal.h"

#include "pcx_rle.h"

#include <stdlib.h>
#include <string.h>

#define PCX_HEADER_SIZE 128

static void put16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFF);
    p[1] = (uint8_t)(v >> 8);
}

static uint16_t get16(const uint8_t *p)
{
    return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}

static void pack_line_2bpp(const uint8_t *row, int width,
                           uint8_t *packed, int count)
{
    memset(packed, 0, (size_t)count);
    for (int x = 0; x < width; x++)
        packed[x >> 2] |= (uint8_t)((row[x] & 3) << (6 - 2 * (x & 3)));
}


uint8_t *pcx_write_2bpp_packed(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[12], int *outSize)
{
    if (!pixels || !palette || !outSize || width < 1 || height < 1)
        return NULL;

    //### BitsPerPixel / Colors / PCX BitsPerPixel / Planes - Calculations 1/2: Scanline ###
    // Real BitsPerPixel -> bytes per scanline (even, per Spec). Geometry table: COMPANION.md, section 1.
    int bytesPerLine = (width * 2 + 7) / 8;
    if (bytesPerLine & 1)
        bytesPerLine++;

    *outSize = 0;

    size_t capacity = PCX_HEADER_SIZE +
                      (size_t)height * (2u + 2u * (size_t)bytesPerLine) + 8u;
    uint8_t *out = new unsigned char[capacity];
    if (!out)
        return NULL;
    memset(out, 0, capacity);

    uint8_t *h = out;
    h[0] = 0x0A;                              /* PCX magic */
    h[1] = 5;                                 /* Version 5 */
    h[2] = 1;                                 /* RLE encoding */
    h[3] = 2;                                 /* 2 bits per pixel */
    put16(h + 4, 0);                          /* Xmin */
    put16(h + 6, 0);                          /* Ymin */
    put16(h + 8, (uint16_t)(width - 1));      /* Xmax */
    put16(h + 10, (uint16_t)(height - 1));    /* Ymax */
    put16(h + 12, 72);                        /* Horizontal resolution */
    put16(h + 14, 72);                        /* Vertical resolution */
    memcpy(h + 16, palette, 12);              /* 4 colors -> 48-byte palette */
    h[65] = 1;                                /* NPlanes = 1 */
    put16(h + 66, (uint16_t)bytesPerLine);    /* BytesPerLine incl. padding */
    put16(h + 68, 1);                         /* PaletteInfo = color */

    uint8_t *packed = new unsigned char[(size_t)bytesPerLine];
    uint8_t *line = new unsigned char[2u * (size_t)bytesPerLine + 2u];
    if (!packed || !line) {
        delete[] out;
        delete[] packed;
        delete[] line;
        return NULL;
    }

    uint8_t *p = out + PCX_HEADER_SIZE;
    //### BitsPerPixel / Colors / PCX BitsPerPixel / Planes - Calculations 2/2: Normalize ###
    // The linear pixel row is reshaped into the PCX layout here (packed bits or planes).
    // RLE comes after - never mixed in. This is where the geometry of the format lives.
    for (int y = 0; y < height; y++) {
        pack_line_2bpp(pixels + (size_t)y * (size_t)width, width,
                       packed, bytesPerLine);
        int n = rle_line(packed, bytesPerLine, line);
        memcpy(p, line, (size_t)n);
        p += n;
    }

    delete[] packed;
    delete[] line;
    *outSize = (int)(p - out);
    return out;
}


int pcx_read_2bpp_packed(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[12])
{
    if (!file || !pixels || !palette || fileSize < PCX_HEADER_SIZE)
        return -1;
    if (file[0] != 0x0A || file[2] != 1 || file[3] != 2 || file[65] != 1)
        return -1;

    if (palette)
        memcpy(palette, file + 16, 12);

    int bytesPerLine = get16(file + 66);
    uint16_t xmin, ymin;
    xmin = get16(file + 4);
    ymin = get16(file + 6);
    int imgWidth = get16(file + 8) - xmin + 1;
    int imgHeight = get16(file + 10) - ymin + 1;
    if (imgWidth != width || imgHeight != height || bytesPerLine < (width * 2 + 7) / 8)
        return -1;

    uint8_t *packed = new unsigned char[(size_t)bytesPerLine];
    if (!packed)
        return -1;

    int pos = PCX_HEADER_SIZE;
    int result = 0;
    for (int y = 0; y < height && result == 0; y++) {
        result = rle_read_line(file, fileSize, &pos, packed, bytesPerLine);
        if (result == 0) {
            uint8_t *row = pixels + (size_t)y * (size_t)width;
            for (int x = 0; x < width; x++)
                row[x] = (uint8_t)((packed[x >> 2] >> (6 - 2 * (x & 3))) & 3);
        }
    }

    delete[] packed;
    return result;
}
