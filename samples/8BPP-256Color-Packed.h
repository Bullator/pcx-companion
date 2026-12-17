#ifndef PCX_8BPP_256COLOR_PACKED_H
#define PCX_8BPP_256COLOR_PACKED_H

#include <stdint.h>

/*
 * PCX with 1 plane of 8 bits (BitsPerPixel = 8, NPlanes = 1) = 256 colors.
 * Packed, one byte per pixel. The 256-color palette (768 bytes, RGB one
 * byte each) sits at the END of the file, introduced by 0x0C. The palette
 * bytes are written RAW 8-bit -- "nobody rounds in this machine"
 * (no 6-bit scaling when saving).
 *
 * pixels  : width*height bytes, row by row from top left, values 0..255.
 * palette : 256 color entries of RGB (768 bytes).
 * outSize : size of the returned buffer in bytes.
 *
 * Returns: malloc buffer (free with free()), NULL on error.
 */
uint8_t *pcx_write_8bpp(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[768], int *outSize);

/* Reads an 8-bit PCX file back into the linear pixel array.
 * pixels   : buffer with room for width*height bytes (values 0..255).
 * palette  : receives 768 bytes RGB (256 entries).
 * Returns: 0 on success, -1 on format/structure errors.
 */
int pcx_read_8bpp(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[768]);

#endif
