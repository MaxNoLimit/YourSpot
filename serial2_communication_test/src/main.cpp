#include <mainheader.h>


void setup()
{
  Serial.begin(115200);
  Serial2.begin(115200, SERIAL_8N1, RXD2, TXD2);
  pinMode(LED_BUILTIN, OUTPUT);
  Serial.println("\n Loop Program test");
}
void loop()
{
  char message = Serial2.read();
  Serial.println(message);
  if (message == '1')
  {
    digitalWrite(LED_BUILTIN, HIGH);
    /* code */
  }
  else
  {
    digitalWrite(LED_BUILTIN, LOW);
    /* code */
  }
  delay(1000);

  // Serial2.println("1");
  // delay(1000);
  // Serial2.println("0");
  // delay(1000);
}