#ifndef PCX_HEADER_H
#define PCX_HEADER_H

#include "pcx_types.h"

/*
 * pcx_header.h -- THE PCX file header, described once, used by all
 * sample writers and readers. Field layout and comments follow the
 * annotated WPCX_FILEHEADER from WizPaint-X's WIZPCX.H (Dino):
 * the field names speak, the comments carry the scars.
 *
 * REMEMBER:
 *  * Geometry never comes from the Version byte, and a file is
 *    never rejected on the Version byte alone. History, not geometry.
 *  * Real bits per pixel = BitsPerPlane * NumPlanes. The PCX fields
 *    are only a factorization. See COMPANION.md, section 1.
 *  * PCX is an x86-born format: every multi-byte field is
 *    little-endian. Filling/reading through this struct assumes a
 *    little-endian machine (any DOS/Windows/x86 target). On a
 *    big-endian host, write the fields byte by byte instead.
 *  * Every multi-byte field sits at an even offset (MinX @ 4, Pal16
 *    @ 16, BytesPerLine @ 66 ...), so 2-byte packing pads nothing.
 *    But "happens to pad nothing" is not a contract -- the size
 *    check below fails the build loudly if a compiler pads anyway.
 */

// The reason for the pragmas: the struct is written to / read from the
// file as ONE block of bytes -- its memory layout IS the file format.
// Division of labor: the pragma SHAPES the layout, the size check
// below PROVES the result at compile time (it does not enforce -- it
// detects, loudly), and PCX_HEADER_SIZE = sizeof(...) BINDS the file
// I/O to whatever the struct really is.
#ifdef __WATCOMC__
#pragma option -zp2
#elif defined(__BORLANDC__)
#pragma option -a-
#else
#pragma pack(push, 1)
#endif

struct PCX_FILEHEADER               // Must be 128 bytes long!
{
    uint8_t  Manufacturer;          // @ 0    Must be 10 = "Zsoft"!

    uint8_t  Version;               // @ 1    0,2,3,4,5 -- history, not geometry:
                                    //          0 = PC Paintbrush v2.5, fixed EGA palette
                                    //          2 = v2.8, modifiable EGA palette
                                    //          3 = v2.8, without palette
                                    //          4 = PC Paintbrush for Windows
                                    //          5 = v3.0 / PC Paintbrush Plus /
                                    //              Plus for Windows / Publisher's
                                    //              Paintbrush, all 24-bit files
    uint8_t  Encoding;              // @ 2    0 = uncompressed: nearly unsupported,
                                    //          no standard! 1 = RLE

    uint8_t  BitsPerPlane;          // @ 3    1,2,4,8. Original name "BitsPerPixel"
                                    //        -- misleading: it is per PLANE!

    int16_t  MinX;                  // @ 4    Window, left top corner
    int16_t  MinY;                  // @ 6
    int16_t  MaxX;                  // @ 8    Window, right bottom corner
    int16_t  MaxY;                  // @ 10
                                    //        In the wild these can go negative:
                                    //        signed 16-bit, never mask into WORD.
    int16_t  DPIH;                  // @ 12   Unreliable
    int16_t  DPIV;                  // @ 14   Unreliable

    uint8_t  Pal16[48];             // @ 16   48 = 3 * 16 = RGB data for <= 16
                                    //        colors. If 8 bpp, the 256-color
                                    //        palette sits at the END of the file.
                                    //        Historic "CGA color map": no longer
                                    //        supported by PCXv5.

    uint8_t  Reserved;              // @ 64   0 = must always be!

    uint8_t  NumPlanes;             // @ 65   1,2,3,4. Original name "NPlanes".

    int16_t  BytesPerLine;          // @ 66   !!! Bytes per scanline for a
                                    //        SINGLE plane !!! Multiply it by
                                    //        NumPlanes! Must be even (Spec).

    int16_t  PaletteInfo;           // @ 68   1 = color or B/W, 2 = grayscale
    int16_t  ScreenResH;            // @ 70   Unreliable
    int16_t  ScreenResV;            // @ 72   Unreliable
    uint8_t  Reserved2[54];         // @ 74   Zero. Fills the header to 128.
};

#ifdef __WATCOMC__
#elif defined(__BORLANDC__)
#else
#pragma pack(pop)
#endif

// Compile-time guard: if THIS line fails to compile, your compiler pads
// the struct and the header is NOT 128 bytes -- fix the packing, never
// the struct. It detects, it does not enforce; the pragma above shapes.
typedef char PCX_FILEHEADER_SIZE_CHECK[(sizeof(PCX_FILEHEADER) == 128) ? 1 : -1];

// The one header size, tied to the struct so they can never drift apart.
#define PCX_HEADER_SIZE ((int)sizeof(PCX_FILEHEADER))

#endif // PCX_HEADER_H
