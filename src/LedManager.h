#pragma once

#include <stdint.h>

constexpr uint32_t LED_MATRIX_WIDTH = 45;
constexpr uint32_t LED_MATRIX_HEIGHT = 16;

class LedManager {
public:
  void begin();
  void setBrightness(uint8_t brightness);
  uint8_t getBrightness();
  void setLedColor(uint8_t r, uint8_t g, uint8_t b, uint32_t x, uint32_t y);
  void updateLeds();
  void clear();

private:
  struct MatrixRowInfo {
    uint16_t offset;
    uint16_t length;
  };
  int16_t* indexMatrix;
  uint32_t ledCount;

  uint8_t brightness = 3;

  void generateIndexMatrix(MatrixRowInfo* rows);
  int16_t getLedIndex(uint32_t x, uint32_t y);
};
