#ifndef PCX_RLE_H
#define PCX_RLE_H

#include <stdint.h>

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
