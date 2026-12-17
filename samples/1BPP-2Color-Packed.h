#ifndef PCX_1BPP_2COLOR_PACKED_H
#define PCX_1BPP_2COLOR_PACKED_H

#include <stdint.h>

/*
 * PCX with 1 plane of 1 bit (BitsPerPixel = 1, NPlanes = 1) = 2 colors.
 * Packed ("mono"), the classic ZSoft monochrome style.
 * NO planes, NO roto-byte: MSB-first bit packing only.
 * Takes the same pixel array as the 2-bit variant,
 * every value only 0..1.
 *
 * pixels  : width*height bytes, row by row from top left, values 0..1.
 * palette : 2 color entries of RGB (6 bytes), rest of the 12 bytes 0.
 * outSize : size of the returned buffer in bytes.
 *
 * Returns: malloc buffer (free with free()), NULL on error.
 */
uint8_t *pcx_write_1bpp(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[12], int *outSize);

/* Reads a 1-bit/1-plane PCX file back into the linear pixel array.
 * pixels   : buffer with room for width*height bytes (values 0..1).
 * palette  : receives 12 bytes RGB (first 2 palette entries).
 * Returns: 0 on success, -1 on format/structure errors.
 */
int pcx_read_1bpp(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[12]);

#endif
