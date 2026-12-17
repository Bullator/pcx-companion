#ifndef PCX_4BPP_16COLOR_PACKED_H
#define PCX_4BPP_16COLOR_PACKED_H

#include <stdint.h>

/*
 * Standard-compatible 16-color PCX (BitsPerPixel = 4, NPlanes = 1).
 * Takes the same pixel array as the 2-bit variant and writes a PCX
 * that widespread graphics programs (IrfanView etc.) can open too.
 * The color values 0..3 remain palette indices; the palette occupies
 * the first 4 entries of the 48-byte field.
 *
 * pixels  : width*height bytes, row by row from top left, values 0..3.
 * palette : 4 color entries of 3 bytes R,G,B (12 bytes).
 * outSize : size of the returned buffer in bytes.
 *
 * Returns: malloc buffer (free with free()), NULL on error.
 */
uint8_t *pcx_write_4bpp(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[12], int *outSize);

/* Reads a 4-bit PCX file back into the linear pixel array.
 * pixels   : buffer with room for width*height bytes.
 * palette  : receives 12 bytes RGB (first 4 palette entries).
 * Returns: 0 on success, -1 on format/structure errors.
 */
int pcx_read_4bpp(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[12]);

#endif
