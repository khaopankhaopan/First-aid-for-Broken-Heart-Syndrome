#include <Wire.h>
#include "MAX30105.h"
#include "heartRate.h"
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

MAX30105 particleSensor;
BLEServer* pServer;
BLECharacteristic* pCharacteristic;

#define SERVICE_UUID "12345678-1234-1234-1234-123456789abc"
#define CHARACTERISTIC_UUID "abcdefab-1234-1234-1234-abcdefabcdef"

void setup() {
  Serial.begin(115200);
  Wire.begin();
  
  // เริ่ม BLE
  BLEDevice::init("PPG_Wearable");
  pServer = BLEDevice::createServer();
  BLEService *pService = pServer->createService(SERVICE_UUID);
  pCharacteristic = pService->createCharacteristic(
                     CHARACTERISTIC_UUID,
                     BLECharacteristic::PROPERTY_READ |
                     BLECharacteristic::PROPERTY_NOTIFY
                   );
  pCharacteristic->addDescriptor(new BLE2902());
  pService->start();
  pServer->getAdvertising()->start();

  // เริ่ม MAX30102
  if (!particleSensor.begin(Wire, I2C_SPEED_STANDARD)) {
    Serial.println("ไม่พบเซนเซอร์ MAX30102");
    while (1);
  }
  particleSensor.setup(); 
}

void loop() {
  long irValue = particleSensor.getIR();
  if (checkForBeat(irValue) == true) {
    int beatsPerMinute = getBeatsPerMinute();
    Serial.println(beatsPerMinute);
    pCharacteristic->setValue(String(beatsPerMinute).c_str());
    pCharacteristic->notify();
  }
}
