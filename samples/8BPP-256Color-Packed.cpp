#include "8BPP-256Color-Packed.h"

#include "pcx_header.h"
#include "pcx_rle.h"

#include <stdlib.h>
#include <string.h>

#define PLANES 1
#define PAL256_MARKER 0x0C
#define PAL256_BYTES 768

/* 8 bits per pixel: one pixel = one byte, nothing to pack.
 * The copy exists only for the uniform rle_line interface. */
static void pack_line_8bpp(const uint8_t *row, int width, uint8_t *packed,
                           int count)
{
    memcpy(packed, row, (size_t)width);
    memset(packed + width, 0, (size_t)(count - width)); /* Padding = 0 */
}


uint8_t *pcx_write_8bpp_packed(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[768], int *outSize)
{
    if (!pixels || !palette || !outSize || width < 1 || height < 1)
        return NULL;

    //### BitsPerPixel / Colors / PCX BitsPerPixel / Planes - Calculations 1/2: Scanline ###
    // Real BitsPerPixel -> bytes per scanline (even, per Spec). Geometry table: COMPANION.md, section 1.
    int bpl = width;      /* 8 bits = 1 byte per pixel */
    if (bpl & 1)
        bpl++;            /* Spec: BytesPerLine MUST be even */

    *outSize = 0;

    size_t capacity = PCX_HEADER_SIZE +
                      (size_t)height * (2u + 2u * (size_t)bpl) + 8u +
                      1u + PAL256_BYTES;
    uint8_t *out = new unsigned char[capacity];
    if (!out)
        return NULL;
    memset(out, 0, capacity);

    PCX_FILEHEADER *h = (PCX_FILEHEADER *)out;   /* see pcx_header.h */
    h->Manufacturer = 10;                     /* must be 10 = "Zsoft" */
    h->Version = 5;                           /* history, not geometry */
    h->Encoding = 1;                          /* RLE */
    h->BitsPerPlane = 8;                     /* 8 bpp x 1 plane = 256 colors */
    h->MinX = 0;                              /* window, left top corner */
    h->MinY = 0;
    h->MaxX = (int16_t)(width - 1);           /* window, right bottom corner */
    h->MaxY = (int16_t)(height - 1);
    h->DPIH = 72;                             /* unreliable, everyone writes 72 */
    h->DPIV = 72;
    memcpy(h->Pal16, palette, 48);            /* 16 EGA slots (convention); 256-color palette at end of file */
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
        pack_line_8bpp(pixels + (size_t)y * (size_t)width, width,
                       packed, bpl);
        int n = rle_line(packed, bpl, line);
        memcpy(p, line, (size_t)n);
        p += n;
    }

    delete[] packed;
    delete[] line;

    /* 256-color palette at end of file: marker 0x0C + 768 bytes.
     * RAW 8-bit, no scaling -- saving never rounds. */
    *p++ = PAL256_MARKER;
    memcpy(p, palette, PAL256_BYTES);
    p += PAL256_BYTES;

    *outSize = (int)(p - out);
    return out;
}


int pcx_read_8bpp_packed(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[768])
{
    if (!file || !pixels || !palette || fileSize < PCX_HEADER_SIZE)
        return -1;
    const PCX_FILEHEADER *h = (const PCX_FILEHEADER *)file;
    if (h->Manufacturer != 10 || h->Encoding != 1 ||
        h->BitsPerPlane != 8 || h->NumPlanes != PLANES)
        return -1;

    int bpl = h->BytesPerLine;
    int imgWidth = h->MaxX - h->MinX + 1;
    int imgHeight = h->MaxY - h->MinY + 1;
    if (imgWidth != width || imgHeight != height ||
        bpl < width || bpl & 1)
        return -1;

    /* 256-color palette: last 769 bytes of the file (marker + 768).
     * Earlier versions without a palette are not ours to read. */
    if (fileSize < PCX_HEADER_SIZE + 1 + PAL256_BYTES ||
        file[fileSize - 1 - PAL256_BYTES] != PAL256_MARKER)
        return -1;
    memcpy(palette, file + fileSize - PAL256_BYTES, PAL256_BYTES);

    uint8_t *line = new unsigned char[(size_t)bpl];
    if (!line)
        return -1;

    int pos = PCX_HEADER_SIZE;
    int result = 0;
    for (int y = 0; y < height && result == 0; y++) {
        result = rle_read_line(file, fileSize, &pos, line, bpl);
        if (result == 0) {
            memcpy(pixels + (size_t)y * (size_t)width, line,
                   (size_t)width);
        }
    }

    delete[] line;
    return result;
}
