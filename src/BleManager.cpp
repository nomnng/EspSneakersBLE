#include "BleManager.h"

static constexpr uint16_t VALID_RANGE_DESCRIPTOR_UUID = 0x2906;

static constexpr const char* SERVICE_UUID = "9e45d7ad-5ac2-4bcc-a5fb-8b4d9e798ec5";
static constexpr const char* BRIGHTNESS_CHARACTERISTIC_UUID = "3849a9a4-34e8-444d-869d-37be462f3875";
static constexpr const char* LED_PATTERN_CHARACTERISTIC_UUID = "928047fc-0b28-40c1-a328-0fe265cd0643";
static constexpr const char* BATTERY_VOLTAGE_CHARACTERISTIC_UUID = "b7ce738e-4a4e-4784-864e-a1e2b6b7b780";
static constexpr const char* BATTERY_CURRENT_CHARACTERISTIC_UUID = "26f4f771-6e4b-4751-be3b-494c5e09d724";
static constexpr const char* BATTERY_CHARGE_CHARACTERISTIC_UUID = "fdb4779e-cde9-4a6e-b739-cf485c23dd07";

void BleManager::begin(int ledPatternCount) {
  BLEDevice::init("ESP32 Sneakers");
  pServer = BLEDevice::createServer();
  pServer->setCallbacks(this);

  pService = pServer->createService(BLEUUID(SERVICE_UUID), 50);
  initCharacteristics(ledPatternCount);
  pService->start();

  BLEAdvertising *pAdvertising = BLEDevice::getAdvertising();
  pAdvertising->addServiceUUID(SERVICE_UUID);
  pAdvertising->setScanResponse(false);
  BLEDevice::startAdvertising();
}

void BleManager::onConnect(BLEServer* pServer) {
  connected = true;
};

void BleManager::onDisconnect(BLEServer* pServer) {
  connected = false;
  delay(500);
  pServer->startAdvertising();
}

void BleManager::setBrightnessCallbacks(BLECharacteristicCallbacks* callbacks) {
  cBrightness->setCallbacks(callbacks);
}

void BleManager::setLedPatternCallbacks(BLECharacteristicCallbacks* callbacks) {
  cLedPattern->setCallbacks(callbacks);
}

bool BleManager::isConnected() {
  return connected;
}

BLECharacteristic* BleManager::createNotifyCharacteristic(const char* uuid) {
  BLECharacteristic* characteristic = pService->createCharacteristic(uuid, BLECharacteristic::PROPERTY_NOTIFY);
  characteristic->addDescriptor(new BLE2902());
  return characteristic;
}

BLECharacteristic* BleManager::createReadWriteCharacteristic(const char* uuid) {
  BLECharacteristic* characteristic = pService->createCharacteristic(
    uuid,
    BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_WRITE
  );
  return characteristic;
}


void BleManager::initCharacteristics(int ledPatternCount) {
  cBatteryVoltage = createNotifyCharacteristic(BATTERY_VOLTAGE_CHARACTERISTIC_UUID);
  cBatteryCurrent = createNotifyCharacteristic(BATTERY_CURRENT_CHARACTERISTIC_UUID);
  cBatteryCharge = createNotifyCharacteristic(BATTERY_CHARGE_CHARACTERISTIC_UUID);

  cLedPattern = createReadWriteCharacteristic(LED_PATTERN_CHARACTERISTIC_UUID);
  setValidRangeDescriptor(cLedPattern, 1, 0, ledPatternCount);

  cBrightness = createReadWriteCharacteristic(BRIGHTNESS_CHARACTERISTIC_UUID);
  setValidRangeDescriptor(cBrightness, 1, 0, 255);
}

void BleManager::setValidRangeDescriptor(BLECharacteristic* characteristic, uint8_t size, uint32_t min, uint32_t max) {
  BLEDescriptor *pRangeDescriptor = new BLEDescriptor(VALID_RANGE_DESCRIPTOR_UUID);
  
  uint8_t totalSize = size * 2;
  uint8_t* rangeBuffer = new uint8_t[totalSize];

  memcpy(rangeBuffer, &min, size);
  memcpy(rangeBuffer + size, &max, size);

  pRangeDescriptor->setValue(rangeBuffer, totalSize);
  characteristic->addDescriptor(pRangeDescriptor);
  
  delete[] rangeBuffer;
}

void BleManager::notifyBatteryStats(int voltage, int current, int charge) {
  cBatteryVoltage->setValue(voltage);
  cBatteryVoltage->notify();

  cBatteryCurrent->setValue(current);
  cBatteryCurrent->notify();

  cBatteryCharge->setValue(charge);
  cBatteryCharge->notify();
}
