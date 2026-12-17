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

#ifndef PCX_8BPP_256COLOR_PACKED_H
#define PCX_8BPP_256COLOR_PACKED_H

#include "pcx_types.h"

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
 * Returns: new[] buffer (release with delete[]), NULL on failure.
 */
uint8_t *pcx_write_8bpp_packed(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[768], int *outSize);

/* Reads an 8-bit PCX file back into the linear pixel array.
 * pixels   : buffer with room for width*height bytes (values 0..255).
 * palette  : receives 768 bytes RGB (256 entries).
 * Returns: 0 on success, -1 on format/structure errors.
 */
int pcx_read_8bpp_packed(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[768]);

#endif
