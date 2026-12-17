#ifndef PCX_1BPP_2COLOR_PACKED_H
#define PCX_1BPP_2COLOR_PACKED_H

#include <stdint.h>

/*
 * PCX mit 1 Ebene a 1 Bit (BitsPerPixel = 1, NPlanes = 1) = 2 Farben.
 * Packed ("mono"), der klassische ZSoft-Monochrom-Stil.
 * KEINE Ebenen, KEIN Roto-Byte: nur MSB-zuerst-Bitpackung.
 * Nimmt dasselbe Pixel-Array an wie die 2-Bit-Variante,
 * jeder Wert nur 0..1.
 *
 * pixels  : width*height Bytes, zeilenweise von oben links, Werte 0..1.
 * palette : 2 Farbeneintraege a RGB (6 Bytes), Rest der 12 Bytes 0.
 * outSize : Groesse des zurueckgegebenen Buffers in Bytes.
 *
 * Rueckgabe: malloc-Puffer (frei mit free()), NULL bei Fehler.
 */
uint8_t *pcx_write_1bpp(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[12], int *outSize);

/* Liest eine 1-Bit/1-Ebene-PCX-Datei zurueck in das lineare Pixel-Array.
 * pixels   : Puffer mit Platz fuer width*height Bytes (Werte 0..1).
 * palette  : Empfaengt 12 Bytes RGB (erste 2 Palette-Eintraege).
 * Rueckgabe: 0 bei Erfolg, -1 bei Format-/Strukturfehlern.
 */
int pcx_read_1bpp(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[12]);

#endif
