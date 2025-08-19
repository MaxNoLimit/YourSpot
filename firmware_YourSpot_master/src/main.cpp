#include <mainheader.h>


void setup()
{
    Serial.begin(115200);
    WiFi.mode(WIFI_STA);

    // Init ESPNow with a fallback logic
    InitESPNow();

    // Setuping rtc pin and esp deep sleep
    masterSetup();

    // send data when the slot is empty
    checking_slot_and_send_esp_now();
    delay(1000);

    // Go to sleep now
    Serial.println("Going to sleep now");
    delay(1000);
    esp_deep_sleep_start();
}

void loop()
{
    // do nothing
}


