/*
 * METACODE -- how to read this code. (Dino's law)
 *
 * Target: the OLDEST C++ compiler we owe respect to -- Borland
 * C++ 3.1 (1993) and Open Watcom 1.9. Both bit us painfully; both
 * are honored here.
 *   - Plain C++ only: no references, no templates, no exceptions,
 *     no classes in the samples.
 *   - Allocation: new[] / delete[] only -- never mixed with
 *     malloc/free.
 *   - Failure contract: this code early-returns with NULL (pointers)
 *     or 0 / -1 (int results). A 1993 compiler's plain new returns
 *     NULL on failure. A modern compiler's new throws std::bad_alloc
 *     instead -- adapt with new (std::nothrow) to get the NULL
 *     semantics back. NULL is the contract; the throw is your
 *     compiler's dialect.
 *   - Comments: // for lines, block comments do not nest.
 */

#ifndef PCX_1BPP_2COLOR_PACKED_H
#define PCX_1BPP_2COLOR_PACKED_H

#include "pcx_types.h"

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
 * Returns: new[] buffer (release with delete[]), NULL on failure.
 */
uint8_t *pcx_write_1bpp_packed(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[12], int *outSize);

/* Reads a 1-bit/1-plane PCX file back into the linear pixel array.
 * pixels   : buffer with room for width*height bytes (values 0..1).
 * palette  : receives 12 bytes RGB (first 2 palette entries).
 * Returns: 0 on success, -1 on format/structure errors.
 */
int pcx_read_1bpp_packed(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[12]);

#endif
