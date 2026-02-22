#include <Arduino.h>
#include <BLEDevice.h>
#include <BLEUtils.h>
#include <BLEScan.h>
#include <BLEAdvertisedDevice.h>

int scanTime = 5; // Durasi scan dalam detik
BLEScan* pBLEScan;

// Fungsi callback yang dipanggil setiap kali perangkat ditemukan
class MyAdvertisedDeviceCallbacks: public BLEAdvertisedDeviceCallbacks {
    void onResult(BLEAdvertisedDevice advertisedDevice) {
      Serial.printf("Perangkat ditemukan: %s \n", advertisedDevice.toString().c_str());
    }
};

void setup() {
  Serial.begin(115200);
  Serial.println("Memulai Scanning BLE...");

  BLEDevice::init("");
  pBLEScan = BLEDevice::getScan(); // Buat objek scan
  pBLEScan->setAdvertisedDeviceCallbacks(new MyAdvertisedDeviceCallbacks());
  pBLEScan->setActiveScan(true); // Active scan menghabiskan lebih banyak daya tapi lebih cepat
  pBLEScan->setInterval(100);
  pBLEScan->setWindow(99);  // Harus lebih kecil atau sama dengan interval
}

void loop() {
  Serial.println("Scanning...");
  BLEScanResults foundDevices = pBLEScan->start(scanTime, false);
  Serial.print("Perangkat ditemukan: ");
  Serial.println(foundDevices.getCount());
  Serial.println("Scan selesai. Mengulang dalam 5 detik...");
  
  pBLEScan->clearResults();   // Hapus hasil scan dari memori
  delay(5000);
}