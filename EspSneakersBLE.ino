#include <Wire.h>
#include <SparkFunBQ27441.h>
#include "src/LedManager.h"
#include "src/BleManager.h"

#include "src/AnimationPatterns/Animations.h"

// I2C BQ27441 pins
#define SDA_PIN 8  
#define SCL_PIN 9 

bool batteryConnected = false;

LedManager ledManager;
BleManager bleManager;
uint8_t currentAnimationIndex = 0;
AnimationFn currentAnimation = animationFunctions[currentAnimationIndex];

class BrightnessCharacteristicCallBack: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) override {
      if (pCharacteristic->getLength() != 1) {
        return;
      }

      uint8_t *pData = pCharacteristic->getData();
      uint8_t brightness = *pData;
      ledManager.setBrightness(brightness);
    }

    void onRead(BLECharacteristic *pCharacteristic) override {
      uint8_t currentBrightness = ledManager.getBrightness();      
      pCharacteristic->setValue(&currentBrightness, 1);
    }
};

class LedPatternCharacteristicCallBack: public BLECharacteristicCallbacks {
    void onWrite(BLECharacteristic *pCharacteristic) override {
      if (pCharacteristic->getLength() != 1) {
        return;
      }

      uint8_t *pData = pCharacteristic->getData();
      uint8_t ledPattern = *pData;

      if (ledPattern < animationCount) {
        currentAnimationIndex = ledPattern;
        currentAnimation = animationFunctions[currentAnimationIndex];
      }
    }

    void onRead(BLECharacteristic *pCharacteristic) override {
      pCharacteristic->setValue(&currentAnimationIndex, 1);
    }
};

void setup() {
  Serial.begin(115200);

  Wire.begin(SDA_PIN, SCL_PIN);
  if (lipo.begin()) {
    batteryConnected = true;
    Serial.println("Battery successfully found");
  } else {
    Serial.println("Battery is not connected");
  }
  
  ledManager.begin();

  bleManager.begin(animationCount - 1);
  bleManager.setBrightnessCallbacks(new BrightnessCharacteristicCallBack());
  bleManager.setLedPatternCallbacks(new LedPatternCharacteristicCallBack());
}

unsigned long lastUpdateTime = 0;

void loop() {
  unsigned long ms = millis();
  if (ms - lastUpdateTime >= 1000) {
    lastUpdateTime = ms;

    if (bleManager.isConnected()) {
      if (batteryConnected) {
        int voltage = lipo.voltage();
        int current = lipo.current(AVG);
        int charge = lipo.soc();
        bleManager.notifyBatteryStats(voltage, current, charge);
      }
    }
  }

  currentAnimation(ledManager);
  delay(50);
}
