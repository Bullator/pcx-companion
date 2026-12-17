#ifndef PCX_2BPP_4COLOR_PLANAR2_H
#define PCX_2BPP_4COLOR_PLANAR2_H

#include <stdint.h>

/*
 * PCX mit 2 Ebenen a 1 Bit (BitsPerPixel = 1, NPlanes = 2) = 4 Farben.
 * Klassischer Planar-Stil, wie in den alten (CGA-era) PCX-Dateien.
 * Nimmt dasselbe Pixel-Array an wie die 2-Bit-Variante.
 * Eine Ebene traegt das untere Bit (0), die zweite das obere Bit (1)
 * jedes Farbindex; Ebene 0 kommt zuerst in der Scanline.
 *
 * pixels  : width*height Bytes, zeilenweise von oben links, Werte 0..3.
 * palette : 4 Farbeneintraege a RGB (12 Bytes), Eintraege 4-15 bleiben 0.
 * outSize : Groesse des zurueckgegebenen Buffers in Bytes.
 *
 * Rueckgabe: malloc-Puffer (frei mit free()), NULL bei Fehler.
 */
uint8_t *pcx_write_1bp2p(const uint8_t *pixels, int width, int height,
                         const uint8_t palette[12], int *outSize);

/* Liest eine 1-Bit/2-Ebenen-PCX-Datei zurueck in das lineare Pixel-Array.
 * pixels   : Puffer mit Platz fuer width*height Bytes (Werte 0..3).
 * palette  : Empfaengt 12 Bytes RGB (erste 4 Palette-Eintraege).
 * Rueckgabe: 0 bei Erfolg, -1 bei Format-/Strukturfehlern.
 */
int pcx_read_1bp2p(const uint8_t *file, int fileSize,
                   uint8_t *pixels, int width, int height,
                   uint8_t palette[12]);

#endif
