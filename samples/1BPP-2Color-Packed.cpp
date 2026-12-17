#include "1BPP-2Color-Packed.h"

#include "pcx_header.h"
#include "pcx_rle.h"

#include <stdlib.h>
#include <string.h>

#define PLANES 1

/* Packs one 1-bit plane MSB first: pixel 0 -> bit 7. */
static void pack_line_1bpp(const uint8_t *row, int width, uint8_t *packed,
                           int count)
{
    memset(packed, 0, (size_t)count);
    for (int x = 0; x < width; x++)
        packed[x >> 3] |= (uint8_t)((row[x] & 1) << (7 - (x & 7)));
}


uint8_t *pcx_write_1bpp_packed(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[12], int *outSize)
{
    if (!pixels || !palette || !outSize || width < 1 || height < 1)
        return NULL;

    //### BitsPerPixel / Colors / PCX BitsPerPixel / Planes - Calculations 1/2: Scanline ###
    // Real BitsPerPixel -> bytes per scanline (even, per Spec). Geometry table: COMPANION.md, section 1.
    int bpl = (width + 7) / 8;
    if (bpl & 1)
        bpl++;                /* Spec: BytesPerLine MUST be even */

    *outSize = 0;

    size_t capacity = PCX_HEADER_SIZE +
                      (size_t)height * (2u + 2u * (size_t)bpl) + 8u;
    uint8_t *out = new unsigned char[capacity];
    if (!out)
        return NULL;
    memset(out, 0, capacity);

    PCX_FILEHEADER *h = (PCX_FILEHEADER *)out;   /* see pcx_header.h */
    h->Manufacturer = 10;                     /* must be 10 = "Zsoft" */
    h->Version = 5;                           /* history, not geometry */
    h->Encoding = 1;                          /* RLE */
    h->BitsPerPlane = 1;                     /* 1 bpp x 1 plane = 2 colors */
    h->MinX = 0;                              /* window, left top corner */
    h->MinY = 0;
    h->MaxX = (int16_t)(width - 1);           /* window, right bottom corner */
    h->MaxY = (int16_t)(height - 1);
    h->DPIH = 72;                             /* unreliable, everyone writes 72 */
    h->DPIV = 72;
    memcpy(h->Pal16, palette, 12);            /* colors 0-1; rest stays 0 */
    h->NumPlanes = PLANES;
    h->BytesPerLine = (int16_t)bpl;            /* per plane, even -- Calculations 1/2 */
    h->PaletteInfo = 1;                       /* color */

    uint8_t *packed = new unsigned char[(size_t)bpl];
    uint8_t *line = new unsigned char[2u * (size_t)bpl + 2u];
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
        pack_line_1bpp(pixels + (size_t)y * (size_t)width, width,
                       packed, bpl);
        int n = rle_line(packed, bpl, line);
        memcpy(p, line, (size_t)n);
        p += n;
    }

    delete[] packed;
    delete[] line;
    *outSize = (int)(p - out);
    return out;
}


int pcx_read_1bpp_packed(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[12])
{
    if (!file || !pixels || !palette || fileSize < PCX_HEADER_SIZE)
        return -1;
    const PCX_FILEHEADER *h = (const PCX_FILEHEADER *)file;
    if (h->Manufacturer != 10 || h->Encoding != 1 ||
        h->BitsPerPlane != 1 || h->NumPlanes != PLANES)
        return -1;

    memcpy(palette, h->Pal16, 12);
    int bpl = h->BytesPerLine;
    int imgWidth = h->MaxX - h->MinX + 1;
    int imgHeight = h->MaxY - h->MinY + 1;
    if (imgWidth != width || imgHeight != height ||
        bpl < (width + 7) / 8 || bpl & 1)
        return -1;

    uint8_t *line = new unsigned char[(size_t)bpl];
    if (!line)
        return -1;

    int pos = PCX_HEADER_SIZE;
    int result = 0;
    for (int y = 0; y < height && result == 0; y++) {
        result = rle_read_line(file, fileSize, &pos, line, bpl);
        if (result == 0) {
            uint8_t *row = pixels + (size_t)y * (size_t)width;
            for (int x = 0; x < width; x++)
                row[x] = (uint8_t)((line[x >> 3] >> (7 - (x & 7))) & 1);
        }
    }

    delete[] line;
    return result;
}
