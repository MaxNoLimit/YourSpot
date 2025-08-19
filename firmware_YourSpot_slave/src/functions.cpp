#include <mainheader.h>

FirebaseData fbdo;
FirebaseConfig config;
FirebaseAuth auth;

char* saved_SSID;
char* saved_Password;

typedef struct struct_message
{
  int id;
  bool stateSignal;
} struct_message;

struct_message next_master_p, previous_master_p;

struct_message slot_1, slot_2, slot_3;

struct_message slotStruct[3] = {slot_1, slot_2, slot_3};

int nCount = 0;
bool test = false;

// Init ESP Now with fallback
void InitESPNow()
{
  if (esp_now_init() == ESP_OK)
  {
    Serial.println("ESPNow Init Success");
  }
  else
  {
    Serial.println("ESPNow Init Failed");
    ESP.restart();
  }
  Serial.printf(saved_SSID);
  Serial.println("\n");
  Serial.printf(saved_Password);
}

// // config AP SSID
// void configDeviceAP()
// {
//   String Prefix = "Slave:";
//   String Mac = WiFi.macAddress();
//   String SSID = Prefix + Mac;
//   String Password = "123456789";
//   bool result = WiFi.softAP(SSID.c_str(), NULL, CHANNEL, 0);
//   if (!result)
//   {
//     Serial.println("AP Config failed.");
//   }
//   else
//   {
//     Serial.println("AP Config Success. Broadcasting with AP: " + String(SSID));
//   }
// }

// callback when data is recv from Master
void OnDataRecv(const uint8_t *mac_addr, const uint8_t *data, int data_len)
{
  memcpy(&next_master_p, data, sizeof(next_master_p));
  slotStruct[next_master_p.id - 1].stateSignal = next_master_p.stateSignal;
  Serial.println("Data received from Master");

  updatingFirebase();
}

// config firebase
void firebaseConfig()
{
  // API key for firebase
  config.api_key = API_KEY;

  // Config for firebase
  config.database_url = DATABASE_URL;

  // Sign up for firebase
  Serial.println("Sign up to firebase");
  if (Firebase.signUp(&config, &auth, "", ""))
  {
    Serial.println("Sign up success");
    digitalWrite(LED_BUILTIN, HIGH);
  }
  else
  {
    Serial.printf("Sign up failed: %s\n", config.signer.signupError.message.c_str());
  }

  // Begin connection to firebase
  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);
  fbdo.setBSSLBufferSize(4096, 1024);
}

void wifiManagerSetup()
{
  WiFi.mode(WIFI_AP_STA);
  WiFi.softAP("YourSpot Device", NULL, 1, 0, 4);
  WiFiManager wifiManager;
  wifiManager.autoConnect("YourSpot Device");

  // Save SSID and Password to string
  String ssid = wifiManager.getWiFiSSID();
  String password = wifiManager.getWiFiPass();
  saved_SSID = new char[ssid.length() + 1];
  saved_Password = new char[password.length() + 1];
  ssid.toCharArray(saved_SSID, ssid.length() + 1);
  password.toCharArray(saved_Password, password.length() + 1);

  wifiManager.disconnect();
}

// void testFirebase()
// {
//   Firebase.RTDB.setInt(&fbdo, "/count", nCount);
//   nCount++;
//   Firebase.RTDB.setBool(&fbdo, "/slot1", test);
//   test = !test;
//   delay(1000);
// }

void updatingFirebase()
{
  WiFi.mode(WIFI_STA);
  WiFi.begin(saved_SSID, saved_Password);
  Serial.print("Connecting to WiFi ..");
  while (WiFi.status() != WL_CONNECTED)
  {
    Serial.print('.');
    delay(1000);
  }
  Serial.println(WiFi.localIP());

  firebaseConfig();

  Firebase.RTDB.setBool(&fbdo, "/slot1", slotStruct[0].stateSignal);
  Firebase.RTDB.setBool(&fbdo, "/slot2", slotStruct[1].stateSignal);
  Firebase.RTDB.setBool(&fbdo, "/slot3", slotStruct[2].stateSignal);
  WiFi.disconnect();
}
