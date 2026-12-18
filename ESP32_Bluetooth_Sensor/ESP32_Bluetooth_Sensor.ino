// Classic ESP32 with HC-SR04. TRIG GPIO 18.
// ECHO must go through a 1k/2k voltage divider to GPIO 19.
#include <BLEDevice.h>
#include <BLEServer.h>
#include <BLEUtils.h>
#include <BLE2902.h>

const int TRIG = 18;
const int ECHO = 19;
const char* SERVICE_ID = "a9b10001-6f43-4d58-9c23-14a27e8b5100";
const char* CHARACTERISTIC_ID = "a9b10002-6f43-4d58-9c23-14a27e8b5100";
BLECharacteristic* jumpCharacteristic;
bool armed = true;
int farReadings = 0;

class ServerCallbacks : public BLEServerCallbacks {
  void onDisconnect(BLEServer* server) override {
    BLEDevice::startAdvertising();
  }
};

void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);
  digitalWrite(TRIG, LOW);
  Serial.begin(115200);
  BLEDevice::init("Milo Sensor");
  BLEServer* server = BLEDevice::createServer();
  server->setCallbacks(new ServerCallbacks());
  BLEService* service = server->createService(SERVICE_ID);
  jumpCharacteristic = service->createCharacteristic(
    CHARACTERISTIC_ID, BLECharacteristic::PROPERTY_READ | BLECharacteristic::PROPERTY_NOTIFY);
  jumpCharacteristic->addDescriptor(new BLE2902());
  service->start();
  BLEAdvertising* advertising = BLEDevice::getAdvertising();
  advertising->addServiceUUID(SERVICE_ID);
  advertising->start();
}

void loop() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  unsigned long us = pulseIn(ECHO, HIGH, 30000UL);
  float cm = us * 0.0343f / 2.0f;

  if (us && cm >= 2 && cm < 10) {
    farReadings = 0;
    if (armed) {
      Serial.println("JUMP");
      jumpCharacteristic->setValue("JUMP");
      jumpCharacteristic->notify();
      armed = false;
    }
  } else if (!us || cm >= 12) {
    if (++farReadings >= 3) { armed = true; farReadings = 0; }
  } else {
    farReadings = 0;
  }
  delay(60);
}

