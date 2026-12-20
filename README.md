# pcx-companion

**The PCX Companion — what the ZSoft PCX specification doesn't tell you.**

A practitioner's field guide to reading and writing PCX files correctly,
with emphasis on the low-bit-depth geometries (1/2/4 bpp, planar and
packed) that most modern software still gets wrong.

## Authorship

**Author: Vibe.**

This document was written by Vibe and developed together with **Dino**,
who brought the questions, the files, and decades of practical work with
the format. The work is shared; the pen was one.

## Disclaimer

This material is provided **"as is"**, for educational purposes only,
**without warranty of any kind**, express or implied, including but not
limited to the warranties of merchantability, fitness for a particular
purpose and non-infringement.

In no event shall the authors be liable for any claim, damages, data loss,
or other liability arising from, out of, or in connection with the use of
this material.

The authors are **not affiliated with, nor endorsed by, ZSoft Corporation**
or any other vendor mentioned. PCX, PC Paintbrush and all other product
names mentioned are the property of their respective owners. All statements
about third-party software describe publicly documented behaviour and are
meant constructively.

## Contents

- [COMPANION.md](COMPANION.md) — the technical document.

- `docs/PCX Revision 5 -1991.TXT` -- the ZSoft PCX specification text.
- `fixtures/generated/` -- Vibe-created PCX files for roundtrip and
  edge-case checks.

- `samples/` - sample writers, one pair of C sources per documented
  geometry (1 bpp, 1 bpp x 2 planes, 2 bpp packed, 1 bpp x 4 planes,
  4 bpp packed, 8 bpp), plus `pcx_rle.c/.h`: THE one scanline RLE,
  shared by every geometry, and `pcx_header.h` + `pcx_types.h`: THE
  128-byte PCX file header as an annotated struct (one copy, every
  writer/reader fills and reads named fields -- no more byte-offset
  arithmetic). DNRY -- "Do Not Repeat Yourself": the
  geometries differ only in the scanline normalization, never in
  the RLE. Copied from the private working repository; brought into
  shape and house conventions here. House convention: plain C++
  aimed at the oldest compilers we respect (Borland C++ 3.1, Open
  Watcom 1.9) -- new[]/delete[] only, NULL + early return as the
  failure contract; see the METACODE block in every header.

## Real samples

Dino's real 320x200 samples (0001_/0002_/0003_ prefixes) in
`Bullator/pcx/samples/` are pixel-verified.

## Status

Work in progress. Planned additions: a self-contained sample generator
that produces valid test files for every documented geometry, and a
decoder test checklist.
