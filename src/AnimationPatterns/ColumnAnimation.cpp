#include "Animations.h"

static int currentColumn = 0;

void columnAnimationFunction(LedManager& ledManager) {
  for (int y = 0; y < LED_MATRIX_HEIGHT; y++) {
    for (int x = 0; x < LED_MATRIX_WIDTH; x++) {
      int color = (currentColumn == x) ? 255 : 0;
      ledManager.setLedColor(color, color , color, x, y);
    }
  }

  ledManager.updateLeds();

  if (++currentColumn >= LED_MATRIX_WIDTH) {
    currentColumn = 0;
  }
}
