#include "Animations.h"

static int currentRow = 0;

void rowAnimationFunction(LedManager& ledManager) {
  ledManager.clear();
  int color = 255;
  for (int x = 0; x < LED_MATRIX_WIDTH; x++) {
    ledManager.setLedColor(color, color , color, x, currentRow);
  }

  ledManager.updateLeds();

  if (++currentRow >= LED_MATRIX_HEIGHT) {
    currentRow = 0;
  }
}
