#include <Wire.h>
void setup() {
  pinMode(16, OUTPUT); digitalWrite(16, HIGH);
  Serial.begin(115200);
  Wire.begin(4, 5);
}
void loop() {
  Wire.requestFrom((uint8_t)0x3C, (uint8_t)1);
  if (Wire.available()) Serial.printf("STATUS=0x%02X\n", Wire.read());
  delay(1000);
}
