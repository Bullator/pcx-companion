#ifndef PCX_2BPP_4COLOR_PLANAR2_H
#define PCX_2BPP_4COLOR_PLANAR2_H

#include <stdint.h>

/*
 * PCX with 2 planes of 1 bit (BitsPerPixel = 1, NPlanes = 2) = 4 colors.
 * Classic planar style, as in the old (CGA era) PCX files.
 * Takes the same pixel array as the 2-bit variant.
 * One plane carries the low bit (0), the second the high bit (1)
 * of every color index; plane 0 comes first in the scanline.
 *
 * pixels  : width*height bytes, row by row from top left, values 0..3.
 * palette : 4 color entries of RGB (12 bytes), entries 4-15 stay 0.
 * outSize : size of the returned buffer in bytes.
 *
 * Returns: malloc buffer (free with free()), NULL on error.
 */
uint8_t *pcx_write_1bp2p(const uint8_t *pixels, int width, int height,
                         const uint8_t palette[12], int *outSize);

/* Reads a 1-bit/2-plane PCX file back into the linear pixel array.
 * pixels   : buffer with room for width*height bytes (values 0..3).
 * palette  : receives 12 bytes RGB (first 4 palette entries).
 * Returns: 0 on success, -1 on format/structure errors.
 */
int pcx_read_1bp2p(const uint8_t *file, int fileSize,
                   uint8_t *pixels, int width, int height,
                   uint8_t palette[12]);

#endif
