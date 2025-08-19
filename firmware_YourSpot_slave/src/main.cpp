#include <mainheader.h>



void setup(){
  Serial.begin(115200);
  pinMode(LED_BUILTIN, OUTPUT);
  
  // WiFi and WiFiManager setup
  wifiManagerSetup();

  // // config AP SSID
  // configDeviceAP();

  // // config firebase
  // firebaseConfig();

  // Init ESP-NOW
  InitESPNow();

  // Once ESPNow is successfully Init, Now we define our callbacks
  esp_now_register_recv_cb(OnDataRecv);

}

void loop(){
  // testFirebase();
}
