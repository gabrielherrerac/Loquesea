#include <Arduino.h>

void setup() {
  Serial.begin(115200);
  while (!Serial) { delay(10); }
  Serial.println("Hello PlatformIO");
  pinMode(LED_BUILTIN, OUTPUT);
}

void loop() {
  Serial.println("tick");
  digitalWrite(LED_BUILTIN, HIGH);
  delay(1000);
  digitalWrite(LED_BUILTIN, LOW);
  delay(1000);
}