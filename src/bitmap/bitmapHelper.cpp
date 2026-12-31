#include "bitmapHelper.h"

Bounds BitmapHelper::getBitmapBounds(const unsigned char* bitmap, int width, int height, bool activeLow) {
  int bytesPerRow = (width + 7) / 8;
  Bounds b = { width, height, -1, -1, true };

  for (int y = 0; y < height; y++) {
    for (int x = 0; x < width; x++) {
      // Byte direkt aus dem Flash-Speicher (PROGMEM) lesen
      uint8_t byteVal = pgm_read_byte(&bitmap[y * bytesPerRow + (x / 8)]);
      bool bitSet = (byteVal >> (7 - (x % 8))) & 0x01;

      // activeLow = true, da bei dir 0 = sichtbar und 1 = leer ist
      bool isVisible = activeLow ? !bitSet : bitSet;

      if (isVisible) {
        if (x < b.minX) b.minX = x;
        if (x > b.maxX) b.maxX = x;
        if (y < b.minY) b.minY = y;
        if (y > b.maxY) b.maxY = y;
        b.empty = false;
      }
    }
  }
  return b;
}