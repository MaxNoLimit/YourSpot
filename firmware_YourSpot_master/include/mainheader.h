#include <Arduino.h>
#include <driver/rtc_io.h>
#include <esp_now.h>
#include <WiFi.h>


#define IR_OUTPUT_1 GPIO_NUM_15
#define WAKEUP_TRINGGER GPIO_NUM_13
#define uS_TO_SEC_FACTOR 1000000
#define TIME_TO_SLEEP 5
#define CHANNEL 0




void InitESPNow();
void manageSlave();
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status);
void checking_slot_and_send_esp_now();
void masterSetup();






