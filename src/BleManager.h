#pragma once

#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

class BleManager : public BLEServerCallbacks {
public:
  void begin(int ledPatternCount = 0);
  void setBrightnessCallbacks(BLECharacteristicCallbacks* callbacks);
  void setLedPatternCallbacks(BLECharacteristicCallbacks* callbacks);
  void notifyBatteryStats(int voltage, int current, int charge);
  bool isConnected();
private:
  BLEServer* pServer = NULL;
  BLEService* pService;
  bool connected = false;

  BLECharacteristic* cBatteryVoltage;
  BLECharacteristic* cBatteryCurrent;
  BLECharacteristic* cBatteryCharge;
  BLECharacteristic* cBrightness;
  BLECharacteristic* cLedPattern;
  BLECharacteristic* cTest;

  void onConnect(BLEServer* pServer) override;
  void onDisconnect(BLEServer* pServer) override;
  BLECharacteristic* createNotifyCharacteristic(const char* uuid);
  BLECharacteristic* createReadWriteCharacteristic(const char* uuid);

  void initCharacteristics(int ledPatternCount = 0);
  void setValidRangeDescriptor(BLECharacteristic* characteristic, uint8_t size, uint32_t min, uint32_t max);
};