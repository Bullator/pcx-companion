#ifndef PCX_2BPP_4COLOR_PACKED_ILLEGAL_H
#define PCX_2BPP_4COLOR_PACKED_ILLEGAL_H

#include <stdint.h>

/*
 * Writes a 2-bit PCX image (indexed colors, RLE encoded) into a
 * buffer that can be saved as a complete PCX file.
 *
 * pixels  : width*height bytes, row by row from top left,
 *           every value only 0..3 (2 bits per pixel).
 * palette : 4 color entries of 3 bytes R,G,B (12 bytes).
 * outSize : size of the returned buffer in bytes.
 *
 * Returns: malloc buffer (free with free()), NULL on error.
 */
uint8_t *pcx_write_2bpp(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[12], int *outSize);

/* Reads a 2-bit PCX file back into the linear pixel array.
 * pixels   : buffer with room for width*height bytes (values 0..3).
 * palette  : receives 4 color entries of RGB (12 bytes).
 * Returns: 0 on success, -1 on format/memory errors.
 */
int pcx_read_2bpp(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[12]);

#endif
