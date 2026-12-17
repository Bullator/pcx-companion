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

#ifndef PCX_2BPP_4COLOR_PACKED_ILLEGAL_H
#define PCX_2BPP_4COLOR_PACKED_ILLEGAL_H

#include "pcx_types.h"

/*
 * Writes a 2-bit PCX image (indexed colors, RLE encoded) into a
 * buffer that can be saved as a complete PCX file.
 *
 * pixels  : width*height bytes, row by row from top left,
 *           every value only 0..3 (2 bits per pixel).
 * palette : 4 color entries of 3 bytes R,G,B (12 bytes).
 * outSize : size of the returned buffer in bytes.
 *
 * Returns: new[] buffer (release with delete[]), NULL on failure.
 */
uint8_t *pcx_write_2bpp_packed(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[12], int *outSize);

/* Reads a 2-bit PCX file back into the linear pixel array.
 * pixels   : buffer with room for width*height bytes (values 0..3).
 * palette  : receives 4 color entries of RGB (12 bytes).
 * Returns: 0 on success, -1 on format/memory errors.
 */
int pcx_read_2bpp_packed(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[12]);

#endif
