#include "Animations.h"

static int currentColumn = 0;

void columnAnimationFunction(LedManager& ledManager) {
  ledManager.clear();
  int color = 255;
  for (int y = 0; y < LED_MATRIX_HEIGHT; y++) {
    ledManager.setLedColor(color, color , color, currentColumn, y);
  }

  ledManager.updateLeds();

  if (++currentColumn >= LED_MATRIX_WIDTH) {
    currentColumn = 0;
  }
}
