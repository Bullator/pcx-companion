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

#ifndef PCX_RLE_H
#define PCX_RLE_H

#include "pcx_types.h"

/*
 * pcx_rle.h -- THE one scanline RLE for every geometry in samples/.
 *
 * DNRY -- "Do Not Repeat Yourself" (Dino): maintained once, here.
 * Scanline RLE encoding is ALWAYS identical for every PCX geometry.
 * The geometries differ only in the normalization of the scanline
 * (packed vs. planes) before packing / after unpacking. Never the RLE.
 */

/* Encodes exactly one scanline as RLE. Runs always stay inside
 * the line and are limited to 63 bytes at most. */
int rle_line(const uint8_t *src, int n, uint8_t *dst);

/* Decodes exactly one scanline of RLE into dst (bytesPerLine bytes).
 * Returns 0 on success, -1 on truncated or oversized input. */
int rle_read_line(const uint8_t *src, int srcSize, int *pos,
                  uint8_t *dst, int bytesPerLine);

#endif
