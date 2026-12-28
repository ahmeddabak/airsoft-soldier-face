#include <Wire.h>

// Tries several SDA/SCL pin pairs so a swapped or misplaced wire still shows up.
struct PinPair { uint8_t sda, scl; const char *label; };
const PinPair pairs[] = {
  {4, 5,   "SDA=D2(GPIO4)  SCL=D1(GPIO5)  <- expected"},
  {5, 4,   "SDA=D1(GPIO5)  SCL=D2(GPIO4)  (swapped)"},
  {0, 2,   "SDA=D3(GPIO0)  SCL=D4(GPIO2)"},
  {2, 0,   "SDA=D4(GPIO2)  SCL=D3(GPIO0)"},
  {12, 14, "SDA=D6(GPIO12) SCL=D5(GPIO14)"},
  {14, 12, "SDA=D5(GPIO14) SCL=D6(GPIO12)"},
  {13, 14, "SDA=D7(GPIO13) SCL=D5(GPIO14)"},
};

void setup() {
  Serial.begin(115200);
  pinMode(16, OUTPUT);
  digitalWrite(16, HIGH);  // keep the USB-side LED off
  delay(500);
}

void loop() {
  Serial.println("\n=== I2C scan ===");
  for (const auto &p : pairs) {
    Wire.begin(p.sda, p.scl);
    int found = 0;
    for (uint8_t addr = 1; addr < 127; addr++) {
      Wire.beginTransmission(addr);
      if (Wire.endTransmission() == 0) {
        Serial.printf("%s : found 0x%02X\n", p.label, addr);
        found++;
      }
    }
    if (!found) Serial.printf("%s : nothing\n", p.label);
  }
  delay(3000);
}
