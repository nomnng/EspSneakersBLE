#include "Animations.h"

static int currentRow = 0;

void rowAnimationFunction(LedManager& ledManager) {
  for (int y = 0; y < LED_MATRIX_HEIGHT; y++) {
    int color = (currentRow == y) ? 255 : 0;
    for (int x = 0; x < LED_MATRIX_WIDTH; x++) {
      ledManager.setLedColor(color, color , color, x, y);
    }
  }

  ledManager.updateLeds();

  if (++currentRow >= LED_MATRIX_HEIGHT) {
    currentRow = 0;
  }
}
