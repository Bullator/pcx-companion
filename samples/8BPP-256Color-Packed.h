#ifndef PCX_8BPP_256COLOR_PACKED_H
#define PCX_8BPP_256COLOR_PACKED_H

#include <stdint.h>

/*
 * PCX mit 1 Ebene a 8 Bit (BitsPerPixel = 8, NPlanes = 1) = 256 Farben.
 * Packed, ein Byte pro Pixel. Die 256-Farb-Palette (768 Bytes, RGB je
 * 1 Byte) steht am DATEIENDE, eingeleitet durch 0x0C. Die Paletten-
 * Bytes werden ROH 8-Bit geschrieben -- "In dieser Maschine rundet
 * niemand" (keine 6-Bit-Skalierung beim Speichern).
 *
 * pixels  : width*height Bytes, zeilenweise von oben links, Werte 0..255.
 * palette : 256 Farbeneintraege a RGB (768 Bytes).
 * outSize : Groesse des zurueckgegebenen Buffers in Bytes.
 *
 * Rueckgabe: malloc-Puffer (frei mit free()), NULL bei Fehler.
 */
uint8_t *pcx_write_8bpp(const uint8_t *pixels, int width, int height,
                        const uint8_t palette[768], int *outSize);

/* Liest eine 8-Bit-PCX-Datei zurueck in das lineare Pixel-Array.
 * pixels   : Puffer mit Platz fuer width*height Bytes (Werte 0..255).
 * palette  : Empfaengt 768 Bytes RGB (256 Eintraege).
 * Rueckgabe: 0 bei Erfolg, -1 bei Format-/Strukturfehlern.
 */
int pcx_read_8bpp(const uint8_t *file, int fileSize,
                  uint8_t *pixels, int width, int height,
                  uint8_t palette[768]);

#endif
