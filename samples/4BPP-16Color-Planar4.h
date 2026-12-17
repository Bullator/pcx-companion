#ifndef PCX_4BPP_16COLOR_PLANAR4_H
#define PCX_4BPP_16COLOR_PLANAR4_H

#include <stdint.h>

/*
 * PCX mit 4 Ebenen a 1 Bit (BitsPerPixel = 1, NPlanes = 4) = 16 Farben.
 * Der EGA-Stil, den PC Paintbrush/grafische Werkzeuge der Aera
 * (z. B. Graphic Workshop) als "16-Farb-PCX" schrieben.
 *
 * Eine Ebene traegt das jeweilige Bit des Farbindex:
 * Ebene 0 = Bit 0, Ebene 1 = Bit 1, Ebene 2 = Bit 2, Ebene 3 = Bit 3.
 * Die Ebenen folgen in der Scanline hintereinander; RLE bricht nur am
 * Zeilenende, nicht zwischen den Ebenen (wie die Spec es verlangt).
 *
 * pixels  : width*height Bytes, zeilenweise von oben links, Werte 0..15.
 * palette : 16 Farbeneintraege a RGB (48 Bytes).
 * outSize : Groesse des zurueckgegebenen Buffers in Bytes.
 *
 * Rueckgabe: malloc-Puffer (frei mit free()), NULL bei Fehler.
 */
uint8_t *pcx_write_1bp4p(const uint8_t *pixels, int width, int height,
                         const uint8_t palette[48], int *outSize);

/* Liest eine 1-Bit/4-Ebenen-PCX-Datei zurueck in das lineare Pixel-Array.
 * pixels   : Puffer mit Platz fuer width*height Bytes (Werte 0..15).
 * palette  : Empfaengt 48 Bytes RGB (16 Palette-Eintraege).
 * Rueckgabe: 0 bei Erfolg, -1 bei Format-/Strukturfehlern.
 */
int pcx_read_1bp4p(const uint8_t *file, int fileSize,
                   uint8_t *pixels, int width, int height,
                   uint8_t palette[48]);

#endif
