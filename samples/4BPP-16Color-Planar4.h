#ifndef PCX_4BPP_16COLOR_PLANAR4_H
#define PCX_4BPP_16COLOR_PLANAR4_H

#include <stdint.h>

/*
 * PCX with 4 planes of 1 bit (BitsPerPixel = 1, NPlanes = 4) = 16 colors.
 * The EGA style that PC Paintbrush/graphics tools of the era
 * (e.g. Graphic Workshop) wrote as "16-color PCX".
 *
 * One plane carries the respective bit of the color index:
 * plane 0 = bit 0, plane 1 = bit 1, plane 2 = bit 2, plane 3 = bit 3.
 * The planes follow one another in the scanline; RLE breaks only at
 * the end of the line, not between planes (as the spec demands).
 *
 * pixels  : width*height bytes, row by row from top left, values 0..15.
 * palette : 16 color entries of RGB (48 bytes).
 * outSize : size of the returned buffer in bytes.
 *
 * Returns: malloc buffer (free with free()), NULL on error.
 */
uint8_t *pcx_write_1bp4p(const uint8_t *pixels, int width, int height,
                         const uint8_t palette[48], int *outSize);

/* Reads a 1-bit/4-plane PCX file back into the linear pixel array.
 * pixels   : buffer with room for width*height bytes (values 0..15).
 * palette  : receives 48 bytes RGB (16 palette entries).
 * Returns: 0 on success, -1 on format/structure errors.
 */
int pcx_read_1bp4p(const uint8_t *file, int fileSize,
                   uint8_t *pixels, int width, int height,
                   uint8_t palette[48]);

#endif
