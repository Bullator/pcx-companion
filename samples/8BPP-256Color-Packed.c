#include "8BPP-256Color-Packed.h"

#include <stdlib.h>
#include <string.h>

#define PCX_HEADER_SIZE 128
#define PLANES 1
#define PAL256_MARKER 0x0C
#define PAL256_BYTES 768

static void put16(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xFF);
    p[1] = (uint8_t)(v >> 8);
}

static uint16_t get16(const uint8_t *p)
{
    return (uint16_t)(p[0] | ((uint16_t)p[1] << 8));
}

/* 8 Bit pro Pixel: ein Pixel = ein Byte, es gibt nichts zu packen.
 * Die Kopie existiert nur fuer die einheitliche rle_line-Schnittstelle. */
static void pack_line_8bpp(const uint8_t *row, int width, uint8_t *packed,
                           int count)
{
    memcpy(packed, row, (size_t)width);
    memset(packed + width, 0, (size_t)(count - width)); /* Padding = 0 */
}

/* Kodiert genau eine Scanline als RLE. Runs bleiben immer innerhalb
 * der Zeile und sind auf maximal 63 Bytes begrenzt. */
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
    int bpl = width;      /* 8 Bit = 1 Byte pro Pixel */
    if (bpl & 1)
        bpl++;            /* Spec: BytesPerLine MUSS gerade sein */
    return bpl;
}

uint8_t *pcx_write_8bpp(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[768], int *outSize)
{
    if (!pixels || !palette || !outSize || width < 1 || height < 1)
        return NULL;

    int bpl = bytes_per_line(width);

    *outSize = 0;

    size_t capacity = PCX_HEADER_SIZE +
                      (size_t)height * (2u + 2u * (size_t)bpl) + 8u +
                      1u + PAL256_BYTES;
    uint8_t *out = (uint8_t *)calloc(1, capacity);
    if (!out)
        return NULL;

    uint8_t *h = out;
    h[0] = 0x0A;                              /* PCX-Magic */
    h[1] = 5;                                 /* Version 5 (256-Farb-Palette) */
    h[2] = 1;                                 /* RLE-Kodierung */
    h[3] = 8;                                 /* 8 Bit pro Pixel und Ebene */
    put16(h + 4, 0);                          /* Xmin */
    put16(h + 6, 0);                          /* Ymin */
    put16(h + 8, (uint16_t)(width - 1));      /* Xmax */
    put16(h + 10, (uint16_t)(height - 1));    /* Ymax */
    put16(h + 12, 72);                        /* Horizontale Aufloesung */
    put16(h + 14, 72);                        /* Vertikale Aufloesung */
    memcpy(h + 16, palette, 48);              /* 16 EGA-Slots (Konvention) */
    h[65] = PLANES;                           /* NPlanes = 1 */
    put16(h + 66, (uint16_t)bpl);             /* BytesPerLine inkl. Padding */
    put16(h + 68, 1);                         /* PaletteInfo = farbig */

    uint8_t *packed = (uint8_t *)malloc((size_t)bpl);
    uint8_t *line = (uint8_t *)malloc(2u * (size_t)bpl + 2u);
    if (!packed || !line) {
        free(out);
        free(packed);
        free(line);
        return NULL;
    }

    uint8_t *p = out + PCX_HEADER_SIZE;
    for (int y = 0; y < height; y++) {
        pack_line_8bpp(pixels + (size_t)y * (size_t)width, width,
                       packed, bpl);
        int n = rle_line(packed, bpl, line);
        memcpy(p, line, (size_t)n);
        p += n;
    }

    free(packed);
    free(line);

    /* 256-Farb-Palette ans Dateiende: Marker 0x0C + 768 Bytes.
     * ROH 8-Bit, keine Skalierung -- Speichern rundet nicht. */
    *p++ = PAL256_MARKER;
    memcpy(p, palette, PAL256_BYTES);
    p += PAL256_BYTES;

    *outSize = (int)(p - out);
    return out;
}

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

int pcx_read_8bpp(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[768])
{
    if (!file || !pixels || !palette || fileSize < PCX_HEADER_SIZE)
        return -1;
    if (file[0] != 0x0A || file[2] != 1 || file[3] != 8 || file[65] != PLANES)
        return -1;

    int bpl = get16(file + 66);
    int imgWidth = get16(file + 8) - get16(file + 4) + 1;
    int imgHeight = get16(file + 10) - get16(file + 6) + 1;
    if (imgWidth != width || imgHeight != height ||
        bpl < width || bpl & 1)
        return -1;

    /* 256-Farb-Palette: letzte 769 Bytes der Datei (Marker + 768).
     * Vorherige Versionen ohne Palette haben wir nicht zu lesen. */
    if (fileSize < PCX_HEADER_SIZE + 1 + PAL256_BYTES ||
        file[fileSize - 1 - PAL256_BYTES] != PAL256_MARKER)
        return -1;
    memcpy(palette, file + fileSize - PAL256_BYTES, PAL256_BYTES);

    uint8_t *line = (uint8_t *)malloc((size_t)bpl);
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

    free(line);
    return result;
}
