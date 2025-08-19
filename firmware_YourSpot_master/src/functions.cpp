#include <mainheader.h>

typedef struct struct_message
{
    int id = 1;
    bool stateP0;
} struct_message;

struct_message stateSignal;

esp_now_peer_info_t peerInfo;
// master mac address: CC:DB:A7:16:EC:10
RTC_DATA_ATTR uint8_t broadcastAddress[] = {0xCC, 0xDB, 0xA7, 0x16, 0xEC, 0x10};

RTC_DATA_ATTR bool savedState = false;

// Init ESP Now with fallback
void InitESPNow()
{
    if (esp_now_init() == 0)
    {
        Serial.println("ESPNow Init Success");
    }
    else
    {
        Serial.println("ESPNow Init Failed");
        ESP.restart();
    }
    // esp_now_set_self_role(ESP_NOW_ROLE_CONTROLLER);
}

// // Scan for slaves in AP mode
// void ScanForSlave()
// {
//   int8_t scanResults = WiFi.scanNetworks();
//   //reset slaves
//   memset(slaves, 0, sizeof(slaves));
//   SlaveCnt = 0;
//   Serial.println("");
//   if (scanResults == 0) {
//     Serial.println("No WiFi devices in AP Mode found");
//   } else {
//     Serial.print("Found "); Serial.print(scanResults); Serial.println(" devices ");
//     for (int i = 0; i < scanResults; ++i) {
//       // Print SSID and RSSI for each device found
//       String SSID = WiFi.SSID(i);
//       int32_t RSSI = WiFi.RSSI(i);
//       String BSSIDstr = WiFi.BSSIDstr(i);
//       delay(10);
//       // Check if the current device starts with `Slave`
//       if (SSID.indexOf("Slave") == 0) {
//         // SSID of interest
//         Serial.print(i + 1); Serial.print(": ");
//         Serial.print(SSID); Serial.print(" [");
//         Serial.print(BSSIDstr); Serial.print("]");
//         Serial.print(" ("); Serial.print(RSSI);
//         Serial.print(")"); Serial.println("");
//         // Get BSSID => Mac Address of the Slave
//         char macPart[4];
//         macPart[0] = '0';
//         macPart[1] = 'x';

//         macPart[2] = (char)BSSIDstr[0];
//         macPart[3] = (char)BSSIDstr[1];
//         slaves[SlaveCnt].peer_addr[0] = strtol(macPart,0,16);
//         macPart[2] = (char)BSSIDstr[3];
//         macPart[3] = (char)BSSIDstr[4];
//         slaves[SlaveCnt].peer_addr[1] = strtol(macPart,0,16);
//         macPart[2] = (char)BSSIDstr[6];
//         macPart[3] = (char)BSSIDstr[7];
//         slaves[SlaveCnt].peer_addr[2] = strtol(macPart,0,16);
//         macPart[2] = (char)BSSIDstr[9];
//         macPart[3] = (char)BSSIDstr[10];
//         slaves[SlaveCnt].peer_addr[3] = strtol(macPart,0,16);
//         macPart[2] = (char)BSSIDstr[12];
//         macPart[3] = (char)BSSIDstr[13];
//         slaves[SlaveCnt].peer_addr[4] = strtol(macPart,0,16);
//         macPart[2] = (char)BSSIDstr[15];
//         macPart[3] = (char)BSSIDstr[16];
//         slaves[SlaveCnt].peer_addr[5] = strtol(macPart,0,16);

//         SlaveCnt++;
//       }
//     }
//   }

//   if (SlaveCnt > 0) {
//     Serial.print(SlaveCnt); Serial.println(" Slave(s) found, processing..");
//   } else {
//     Serial.println("No Slave Found, trying again.");
//   }

//   // clean up ram
//   WiFi.scanDelete();
// }

// Check if the slave is already paired with the master.
// If not, pair the slave with master

// uint8_t data = 0;
// // send data
// void sendData()
// {
//     data++;
//     for (int i = 0; i < SlaveCnt; i++)
//     {
//         u8 *peer_addr = slaves[i].peer_addr;
//         if (i == 0)
//         { // print only for first slave
//             Serial.print("Sending: ");
//             Serial.println(data);
//         }
//         int result = esp_now_send(peer_addr, &data, sizeof(data));
//         Serial.print("Send Status: ");
//         if (result == 0)
//         {
//             Serial.println("Success " + String(result));
//         }
//         else
//         {
//             Serial.println("Failed " + String(result));
//         }
//         delay(100);
//     }
// }

// // callback when data is sent from Master to Slave
// esp_now_send_cb_t OnDataSent(const uint8_t *mac_addr, u8 status)
// {
//     char macStr[18];
//     snprintf(macStr, sizeof(macStr), "%02x:%02x:%02x:%02x:%02x:%02x",
//              mac_addr[0], mac_addr[1], mac_addr[2], mac_addr[3], mac_addr[4], mac_addr[5]);
//     Serial.print("Last Packet Sent to: ");
//     Serial.println(macStr);
//     Serial.print("Last Packet Send Status: ");
//     Serial.println(status == 0 ? "Delivery Success" : "Delivery Fail");
// }

// callback when data is sent
void OnDataSent(const uint8_t *mac_addr, esp_now_send_status_t status)
{
    Serial.print("\r\nLast Packet Send Status:\t");
    Serial.println(status == ESP_NOW_SEND_SUCCESS ? "Delivery Success" : "Delivery Fail");
}

void masterSetup()
{
    rtc_gpio_pullup_en(IR_OUTPUT_1);
    esp_sleep_enable_timer_wakeup(TIME_TO_SLEEP * uS_TO_SEC_FACTOR);
}

void manageSlave()
{
    // Slave not paired, attempt pair
    memcpy(peerInfo.peer_addr, broadcastAddress, 6);
    peerInfo.encrypt = false;
    peerInfo.channel = CHANNEL; // pick a channel
    // int addStatus = esp_now_add_peer(peerInfo, ESP_NOW_ROLE_CONTROLLER, CHANNEL, NULL, 0);
    int addStatus = esp_now_add_peer(&peerInfo);
    if (addStatus == 0)
    {
        // Pair success
        Serial.println("Pair success");
    }
    else
    {
        Serial.println("Pair failed");
    }
    delay(100);
}

void checking_slot_and_send_esp_now()
{
    if (rtc_gpio_get_level(IR_OUTPUT_1) == LOW && savedState == true)
    {
        /* code */
        savedState = false;
        Serial.println("\nThe slot is occupied, sending to the master");
        stateSignal.stateP0 = true; // assign bool value to struct member
        // Send message via ESP-NOW
        esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *)&stateSignal, sizeof(stateSignal));
        // checking if the message was sent
        if (result == ESP_OK)
        {
            Serial.println("Sent with success");
        }
        else
        {
            Serial.println("Error sending the data");
            Serial.println(esp_err_to_name(result));
        }
    }
    else if (rtc_gpio_get_level(IR_OUTPUT_1) == HIGH && savedState == false)
    {
        /* code */
        savedState = true;
        Serial.println("\nThe slot is empty, sending to the master");
        stateSignal.stateP0 = false; // assign bool value to struct member
        esp_err_t result = esp_now_send(broadcastAddress, (uint8_t *)&stateSignal, sizeof(stateSignal));
        // checking if the message was sent
        if (result == ESP_OK)
        {
            Serial.println("Sent with success");
        }
        else
        {
            Serial.println("Error sending the data");
        }
    }
}