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

#ifndef PCX_4BPP_16COLOR_PLANAR4_H
#define PCX_4BPP_16COLOR_PLANAR4_H

#include "pcx_types.h"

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
 * Returns: new[] buffer (release with delete[]), NULL on failure.
 */
uint8_t *pcx_write_4bpp_planar4(const uint8_t *pixels, int width, int height,
                         const uint8_t palette[48], int *outSize);

/* Reads a 1-bit/4-plane PCX file back into the linear pixel array.
 * pixels   : buffer with room for width*height bytes (values 0..15).
 * palette  : receives 48 bytes RGB (16 palette entries).
 * Returns: 0 on success, -1 on format/structure errors.
 */
int pcx_read_4bpp_planar4(const uint8_t *file, int fileSize,
                   uint8_t *pixels, int width, int height,
                   uint8_t palette[48]);

#endif
