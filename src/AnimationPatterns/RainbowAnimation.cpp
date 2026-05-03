#include "Animations.h"

static int currentOffset = 0;

void rgbAnimationFunction(LedManager& ledManager) {
  for (int y = 0; y < LED_MATRIX_HEIGHT; y++) {
    for (int x = 0; x < LED_MATRIX_WIDTH; x++) {
      int color = (x + y + currentOffset) % 3;
      if (color == 0) {
        ledManager.setLedColor(255, 0 , 0, x, y);
      } else if (color == 1) {
        ledManager.setLedColor(0, 255 , 0, x, y);
      } else if (color == 2) {
        ledManager.setLedColor(0, 0, 255, x, y);
      }
    }
  }

  ledManager.updateLeds();

  if (++currentOffset >= 3) {
    currentOffset = 0;
  }
}
