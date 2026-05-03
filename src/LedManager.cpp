#include "LedManager.h"

#include <FastLED.h>
#include <Arduino.h>

#define LED_TYPE WS2812B
static constexpr uint8_t LED_PIN = 12;

static CRGB* leds;

void LedManager::begin() {
  MatrixRowInfo rows[] = {
    {13, 24},
    {0, 41},
    {0, 43},
    {0, 44},
    {25, 19},
    {31, 14},
    {34, 11},
    {36, 9},
    {36, 9},
    {37, 7},
    {37, 7},
    {37, 6},
    {37, 5},
    {36, 5},
    {36, 4},
    {36, 2}
  };

  generateIndexMatrix(rows);

  leds = new CRGB[ledCount];

  for (int i = 0; i < ledCount; i++) {
    leds[i] = CRGB(0, 0, 0);
  }

  FastLED.addLeds<LED_TYPE, LED_PIN, GRB>(leds, ledCount).setCorrection(TypicalLEDStrip);
  FastLED.setBrightness(brightness);
  FastLED.show();
}

void LedManager::setBrightness(uint8_t brightness) {
  FastLED.setBrightness(brightness);
  FastLED.show();
  this->brightness = brightness;
}

uint8_t LedManager::getBrightness() {
  return brightness;
}

void LedManager::generateIndexMatrix(MatrixRowInfo* rows) {
  ledCount = 0;
  indexMatrix = new int16_t[LED_MATRIX_WIDTH * LED_MATRIX_HEIGHT];

  bool startFromEndOfRow = false; // switch direction every row because leds connected in a zigzag pattern
  for (int y = 0; y < LED_MATRIX_HEIGHT; y++) {
    MatrixRowInfo row = rows[y];
    for (int x = 0; x < LED_MATRIX_WIDTH; x++) {
      int currentX = startFromEndOfRow ? (LED_MATRIX_WIDTH - x - 1) : x;      

      int16_t index = -1;
      if (currentX >= row.offset && currentX < (row.offset + row.length)) {
        index = ledCount++;
      }
      indexMatrix[y * LED_MATRIX_WIDTH + currentX] = index;
    }

    startFromEndOfRow = !startFromEndOfRow;
  }
}

int16_t LedManager::getLedIndex(uint32_t x, uint32_t y) {
  return indexMatrix[y * LED_MATRIX_WIDTH + x];
}

void LedManager::setLedColor(uint8_t r, uint8_t g, uint8_t b, uint32_t x, uint32_t y) {
  int16_t index = getLedIndex(x, y);
  if (index < 0) {
    return;
  }
  leds[index] = CRGB(r, g, b);
}

void LedManager::updateLeds() {
  FastLED.show();
}

void LedManager::clear() {
  FastLED.clear();
}

