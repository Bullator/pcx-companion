#ifndef PCX_2BPP_4COLOR_PACKED_ILLEGAL_H
#define PCX_2BPP_4COLOR_PACKED_ILLEGAL_H

#include <stdint.h>

/*
 * Schreibt ein 2-Bit-PCX-Bild (indizierte Farben, RLE-kodiert) in einen
 * Puffer, der als komplette PCX-Datei gespeichert werden kann.
 *
 * pixels  : width*height Bytes, zeilenweise von oben links,
 *           jeder Wert nur 0..3 (2 Bit pro Pixel).
 * palette : 4 Farbeneintraege a 3 Bytes R,G,B (12 Bytes).
 * outSize : Groesse des zurueckgegebenen Buffers in Bytes.
 *
 * Rueckgabe: malloc-Puffer (frei mit free()), NULL bei Fehler.
 */
uint8_t *pcx_write_2bpp(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[12], int *outSize);

/* Liest eine 2-Bit-PCX-Datei zurueck in das lineare Pixel-Array.
 * pixels   : Puffer mit Platz fuer width*height Bytes (Werte 0..3).
 * palette  : Empfaengt 4 Farbeneintraege a RGB (12 Bytes).
 * Rueckgabe: 0 bei Erfolg, -1 bei Format-/Speicherfehlern.
 */
int pcx_read_2bpp(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[12]);

#endif
