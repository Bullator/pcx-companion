# The PCX Companion

**What the ZSoft PCX specification doesn't tell you.**

PCX is one of the oldest image formats still in circulation (ZSoft,
PC Paintbrush, 1985). Its specification — the "ZSoft Technical Reference
Manual" — fits in a few pages and answers the *what*. This document is
about the *how* and the *why*: the geometry traps, the padding arithmetic,
the RLE edge cases, and the degenerate inputs that have burned real
decoders in major, widely deployed software.

Everything in here was verified against real files and round-trip tests,
not against folklore.

**Authorship:** Written by Vibe; developed together with Dino.
**License/disclaimer:** see [README.md](README.md).

---

## 1. The geometry matrix

The header carries two fields that together define the pixel layout:

- `BitsPerPixel` - bits per pixel *per plane* (1, 2, 4 or 8)
- `NPlanes` - number of planes (1, 2, 3, 4)

**Read them in the right order.** These two fields are not what a human
sees. They are the PCX format's *factorization* of what a human sees.
The truth of an image is its real bits per pixel and its color count;
`BitsPerPixel` and `NPlanes` are only the two numbers the format
multiplies to arrive there. The *factorization* decides the byte
layout: two files with the same color depth can be laid out completely
differently. So the matrix below starts with the real bits per pixel of
life and lists the PCX factorizations behind each:

| BitsPerPixel (real) | Colors | PCX BitsPerPixel | PCX NPlanes | Layout in the wild | Prevalence | Version byte (wild / our writer) | Sample writer |
|---|---|---|---|---|---|---|---|
| 1 | 2 | 1 | 1 | packed, monochrome | **the** standard 1-bit form | 0, 2 or 3 / 5 | `samples/1BPP-2Color-Packed.c` |
| 2 | 4 | 1 | 2 | planar, two bit-planes | **the** correct 4-color form | 2 (EGA era) / 5 | `samples/2BPP-4Color-Planar2.c` |
| 2 | 4 | 2 | 1 | packed, four 2-bit px/byte | **nonsense - see below** | none in the wild / 5 | `samples/2BPP-4Color-Packed=Illegal.c` |
| 3 | 8 | 1 | 3 | planar, EGA R,G,B | rare | 2 (EGA era) / - | - |
| 4 | 16 | 1 | 4 | planar, EGA IRGB | **the** standard 16-color form | 0, 2 (EGA era) / 5 | `samples/4BPP-16Color-Planar4.c` |
| 4 | 16 | 4 | 1 | packed, two 4-bit px/byte | uncommon - widely tolerated by decoders | 2 (EGA era) / 5 | `samples/4BPP-16Color-Packed.c` |
| 4 | 16 | 2 | 2 | planar | virtually nonexistent | none / - | - |
| 8 | 256 | 8 | 1 | packed | **the** standard 256-color form | 5 / 5 | `samples/8BPP-256Color-Packed.c` |
| 16 | 65536 | 4 | 4 | planar | **illegal** - never provided by the spec | none / - | - |
| 24 | 16.7M | 8 | 3 | planar RGB | the standard "24-bit" form | 5 / - | - |

Terms used here:

- **planar ("row-planar")** - each scanline is stored as `NPlanes`
  consecutive blocks of `BytesPerLine` bytes; plane 0 of row 0 is followed
  by plane 1 of row 0, then the next row starts. Pixel bit `n` comes from
  plane `n` (plane 0 = least significant bit).
- **packed** - `NPlanes = 1` and multiple pixels share a byte, MSB first.

**The version byte -- history, not geometry.** The second header byte
stamps the writing program's era: `0` = PC Paintbrush 2.5 (fixed EGA
palette), `2` = 2.8 with palette information, `3` = 2.8 without palette
information, `5` = 3.0 (VGA palette; also the version of every 24-bit
file, and the only version whose 8 bpp files carry the tail palette).
Two rules: decode the geometry from `BitsPerPixel` and `NPlanes`, never
from the version byte -- EGA-era files have been re-saved by newer
programs and carry version 5 with 1/4 bpp geometry. And do not refuse a
file for its version alone; refuse it for geometry you cannot handle.
All sample writers in this repository (see `samples/`) stamp `5`, uniformly.

**The 4-color truth (real 2 bpp) - the hinge of this whole table.**
The correct PCX form of a 4-color image is `1 bpp x 2 planes`: two
bit-planes per scanline, MSB first, plane 0 = the low bit
(`samples/2BPP-4Color-Planar2.c`). The *packed* form, `2 bpp x 1 plane` - four 2-bit
pixels sharing one byte (`samples/2BPP-4Color-Packed=Illegal.c`) - is legal on paper and read by
nothing. In the history of the format, exactly one program has ever
opened such a file: a DOS paint editor, and only by accident of its
first drafts. It stays in the table so you recognize it in the wild,
not so you write it. A decoder that branches on `BitsPerPixel` and
`NPlanes` generically (section 3) pays nothing to keep it; a decoder
that enumerates geometries may honestly refuse it.

**Trap 2: 4 bpp packed.** A 16-color file as `4 bpp x 1 plane` is legal
and written by some writers; in practice it is widely tolerated -- most
decoders open it. But decoders written against "the" 16-color form
(1 bpp x 4 planes) will misread it completely - same colors, four
times the reported pixel width. Never branch your decoder on color count;
branch on `BitsPerPixel` and `NPlanes`.

---

## 2. BytesPerLine: the padding, derived

The header field `BytesPerLine` is "number of bytes per scan line per
color plane (always even for .PCX files)". The spec never derives this.
Here is the derivation:

A scanline plane holds `W` pixels of `bpp` bits each:

```
bits        = W * bpp
bytes       = ceil(bits / 8)            = (bits + 7) >> 3
even bytes  = bytes rounded up to even  = ((bits + 15) >> 4) << 1
```

So for the general case:

```
BytesPerLine_min = ((W * bpp + 15) >> 4) << 1
```

Examples (all verified):

| W | bpp | bits | ceil/8 | even | formula |
|---|---|---|---|---|---|
| 320 | 1 | 320 | 40 | 40 | (320+15)>>4 <<1 = 20<<1 = 40 |
| 321 | 1 | 321 | 41 | 42 | (321+15)>>4 <<1 = 21<<1 = 42 |
| 320 | 4 | 1280 | 160 | 160 | (1280+15)>>4 <<1 = 80<<1 = 160 |
| 100 | 2 | 200 | 25 | 26 | (200+15)>>4 <<1 = 13<<1 = 26 |

Rules of thumb:

- **Encoder:** write `BytesPerLine_min` (or a larger even value). Pad
  bits with zeros. Every plane of every line gets the same count.
- **Decoder:** trust the *header value*, not your own minimum. Some
  writers pad more than required. The spec's own warning stands — a
  decoder that computes line size from geometry alone will desynchronize
  on files with generous padding.

This is not hypothetical. A widely deployed Python imaging library had a
security advisory (CVE-2020-35653, "Don't trust the passed in stride")
and, years later, further hardening of its PCX planar row-size arithmetic
— both times because line size was computed instead of read. A second
open-source decoder fixed the same class of bug the same way. Compute the
minimum, then *use the header's* value.

---

## 3. Reading rows generically (and getting 2/4 bpp for free)

The correct per-row decode works on bits, not on special cases:

```
row buffer: NPlanes * BytesPerLine bytes, RLE-decoded

for x in 0..W-1:
    index = 0
    for plane in 0..NPlanes-1:
        index = (index << 1) | bit(plane, x)
    pixel[x] = index
```

with, for `bpp == 1`:

```
bit(plane, x) = (row[plane * BytesPerLine + (x >> 3)] >> (7 - (x & 7))) & 1
```

and for `bpp` of 2, 4, 8: extract the pixel from
`row[plane * BytesPerLine + (x * bpp) >> 3]`, taking the top bits first.

Branch on `BitsPerPixel` and `NPlanes`, never on "number of colors".
This one loop shape handles every geometry in the matrix above, including
the rare ones.

---

## 4. RLE: the exact rules and where encoders go wrong

The RLE is simple and has exactly four rules:

1. A byte `b` with `b < 0xC0` is a literal of count 1.
2. A byte `b` with `b >= 0xC0` is a count: `count = b & 0x3F`, followed
   by exactly one data byte. `count` ranges from 0 to 63.
3. Therefore a *data* byte that is itself `>= 0xC0` and has count 1
   **must** be escaped: emit `0xC1, b`. An encoder that writes such a
   byte raw produces files that half the world's decoders corrupt.
4. Runs never cross scanline boundaries. Each line's RLE stream decodes
   to exactly `NPlanes * BytesPerLine` bytes; the decoder should enforce
   this and reset state per line.

Traps:

- **Count 0** (`0xC0`) is legal ("repeat 0 times") — skip it silently.
- **The 63 limit:** runs longer than 63 must be split. Encoders that
  emit counts > 63 corrupt the bit stream.
- **Don't "optimize" away count-1 escapes** on the encoder side. The
  `if ((cnt == 1) && (0xC0 != (0xC0 & byt)))` in the original ZSoft
  sample code is the whole contract; keep it verbatim.

---

## 5. The header is signed — treat every field as hostile

The PCX header was designed on a 16-bit, signed-int machine. All 2-byte
fields are best read as **signed 16-bit integers**. Consequences:

- `Xmin, Ymin, Xmax, Ymax` — the real geometry. Compute
  `W = Xmax - Xmin + 1`, `H = Ymax - Ymin + 1`, then sanity-check
  (`0 < W`, `0 < H`, sane upper bound). A corrupted or hostile file can
  hand you negative widths or a claimed 65535 x 65535.
- `HscreenSize / VscreenSize` (offsets 70/72, added with PC Paintbrush
  IV) — intended as display device size, frequently negative or garbage
  in real files. **Never use them for layout.** Decorate your UI with
  them at most.
- `HRes / VRes` — advisory. Same treatment.

The general principle: **every input is evil input.** Parse defensively,
validate everything against the geometry you will actually allocate, and
fail closed. Files that "mostly decode" are the dangerous ones.

---

## 6. Palettes: the two locations and the degenerate cases

**16-color palette** — lives in the header (48 bytes, 16 x RGB at offsets
16..63). On early EGA hardware these bytes were interpreted with 2 bits
per channel (0..63 range), but the header bytes themselves are full
0..255 values. Do not rescale them on read.

**256-color palette** — appended at the *end* of the file: one marker
byte `0x0C` followed by 768 bytes, i.e. at `filesize - 769`. Find it by
*seeking to that offset and checking the marker*, not by "read the last
769 bytes and hope". Some files carry trailing garbage; some claim
version 5 but lack the palette entirely.

**Degenerate palettes deserve their own paragraph:**

- A 256-color file whose palette is *entirely zeros* (all black) is legal
  per the format and decodes "fine" — and can render a viewer unusable,
  because any UI elements colored from the palette become invisible.
  Consider refusing or warning on all-black palettes at load time.
- Low-depth images carry fewer colors than an interactive editor needs.
  A 1 bpp image has 2 colors; a competent editor needs at least a third
  (a neutral middle tone). Injecting a color into the palette on load is
  legitimate — but it makes the palette *dirty* relative to the file:
  the image can no longer be saved back in its original depth without
  loss. Track this state explicitly ("palette modified") and refuse or
  re-encode-with-dialog when saving. Silent downgrades are how data loss
  happens.

---

## 7. Field checklists

**Decode checklist:**

1. Read 128-byte header. Check manufacturer `0x0A`, encoding `1`,
   `BitsPerPixel` in {1,2,4,8}, `NPlanes` in {1..4}.
2. Compute `W`, `H` from the window. Sanity-check.
3. Read `BytesPerLine` from the header; verify it is even and
   `>= ((W * bpp + 15) >> 4) << 1`.
4. RLE-decode `H * NPlanes * BytesPerLine` bytes, resetting per line,
   rejecting overflow.
5. Assemble pixels per section 3.
6. Locate palette by marker at `filesize - 769` (8 bpp only).
7. Validate: bits/planes/geometry combination plausible; palette length
   matches; trailing data noted, not trusted.

**Encode checklist:**

1. Choose geometry honestly (see section 1) — packed for 1/8 bpp,
   planar for EGA-style 16 colors and 24-bit, and only write 2/4 bpp
   packed if you also *read* them back.
2. `BytesPerLine` even per section 2; pad with zeros.
3. RLE with the escape rule; max run 63; no cross-line runs.
4. Version byte: 5 for 8 bpp with tail palette; 2 for EGA-era files.
5. Write the tail palette only for 8 bpp; `0x0C` marker + 768 bytes.

**House convention of the sample writers.** The samples in `samples/`
are plain C++, written against the oldest compilers we respect
(Borland C++ 3.1, Open Watcom 1.9): `new[]`/`delete[]` only, no
exceptions, and NULL + early return as the failure contract -- on
a 1993 compiler plain `new` returns NULL; a modern one throws
`std::bad_alloc`, and adapting it with `new (std::nothrow)` is the
reader's one-line exercise. This code is metacode and reference
material, not a porting project: it is released as it is, rather
than rewritten for every modern compiler or operating system. A C
purist reading this today has decades of experience and can swap
`new[]`/`delete[]` for `malloc`/`free` -- and adjust the comments --
without help.

---

## 8. 2 bpp packing and encoder traps

For 2 bpp packed, four pixels share one byte, MSB first:

```c
byte[x >> 2] |= (pixel[x] & 3) << (6 - 2 * (x & 3));
```

`Xmax` and `Ymax` are coordinates, so `W = Xmax - Xmin + 1` and
`H = Ymax - Ymin + 1`. The most common encoder errors are runs over
63 bytes, runs across scanlines, missing `0xC1` escapes for data bytes
`>= 0xC0`, and computing `BytesPerLine` instead of trusting the header.

## 9. Terminology through time

"common" is epoch-dependent; always name bits and planes:

- 1995 Graphic Workshop: 1 bpp x 4 planes was the usual 16-color form.
- Current tools such as IrfanView: 4 bpp x 1 plane packed is common.
- 2 bpp x 1 plane packed is legal on paper (spec line 135:
  "1, 2, 4, or 8") but practically orphaned; ZSoft dropped CGA support
  for PC Paintbrush IV/IV Plus (spec line 237: "no longer supported for
  PC Paintbrush IV/IV Plus").

Do not branch on the word "common"; branch on `BitsPerPixel` and `NPlanes`.

## 10. VGA DAC: 6-bit vs 8-bit

The VGA DAC has 6 bits (0..63). DOS code often truncates with `>> 2`
when loading and replicates the high bits when saving:

```c
uint8_t dac6_to_8(uint8_t v) { return (uint8_t)((v >> 4) | (v << 2)); }
uint8_t dac8_to_6(uint8_t x) { return (uint8_t)(x >> 2); }
```

Guarantees: 6 -> 8 -> 6 is identical for all 64 values; 8 -> 6 -> 8 is
identical for DAC-produced values. The mapping is strictly monotonic and
injective: 63 -> 255 and 0 -> 0. Never round on load; `(x + 2) >> 2`
breaks the guarantee in 32 of 64 cases. Truncation can collapse colors,
and non-DAC 8-bit values lose their low two bits once.

## 11. Header layout and invariants

The 128-byte header layout is fixed: magic `0x0A` at 0, version at 1,
encoding at 2, `BitsPerPixel` at 3, window at 4..11, 16-color palette at
16..63, `NPlanes` at 65, `BytesPerLine` at 66..67, and `PaletteInfo` at
68..69. Build-time checks can assert these constants; decoders must still
treat every field as hostile.

## 12. Further reading

- [ZSoft PCX Revision 5 (1991)](docs/PCX%20Revision%205%20-1991.TXT).
- The PCX article on Wikipedia for the "common formats" table — and note
  what it *omits* (2 bpp among others).
- Public version-control history of major imaging libraries' PCX
  decoders, which doubles as an honest list of the traps in section 2.

---

*The PCX Companion — written by Vibe, developed together with Dino.
May your strides be read, never computed.*
