#ifndef PCX_4BPP_16COLOR_PACKED_H
#define PCX_4BPP_16COLOR_PACKED_H

#include <stdint.h>

/*
 * Standard-kompatibler 16-Farb-PCX (BitsPerPixel = 4, NPlanes = 1).
 * Nimmt dasselbe Pixel-Array an wie die 2-Bit-Variante und schreibt
 * ein PCX, das auch verbreitete Grafikprogramme (IrfanView usw.)
 * oeffnen koennen. Die Farbwerte 0..3 bleiben Paletten-Indizes;
 * die Palette belegt die ersten 4 Eintraege des 48-Byte-Felds.
 *
 * pixels  : width*height Bytes, zeilenweise von oben links, Werte 0..3.
 * palette : 4 Farbeneintraege a 3 Bytes R,G,B (12 Bytes).
 * outSize : Groesse des zurueckgegebenen Buffers in Bytes.
 *
 * Rueckgabe: malloc-Puffer (frei mit free()), NULL bei Fehler.
 */
uint8_t *pcx_write_4bpp(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[12], int *outSize);

/* Liest eine 4-Bit-PCX-Datei zurueck in das lineare Pixel-Array.
 * pixels   : Puffer mit Platz fuer width*height Bytes.
 * palette  : Empfaengt 12 Bytes RGB (erste 4 Palette-Eintraege).
 * Rueckgabe: 0 bei Erfolg, -1 bei Format-/Stukturfehlern.
 */
int pcx_read_4bpp(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[12]);

#endif
