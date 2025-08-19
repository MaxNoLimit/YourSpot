#include <Arduino.h>
#include <WiFi.h>
#include <WiFiManager.h>
#include <esp_now.h>
#include <Firebase_ESP_Client.h>

#define API_KEY "AIzaSyD8lOnH54uKmLGj-OFrwHYqitzxd_NzODk"
#define DATABASE_URL "https://yourspot-rtdb-default-rtdb.asia-southeast1.firebasedatabase.app/"
#define CHANNEL 1



void OnDataRecv(const uint8_t *mac_addr, const uint8_t *data, int data_len);
void InitESPNow();
// void configDeviceAP();
void firebaseConfig();
void wifiManagerSetup();
// void testFirebase();
void updatingFirebase();