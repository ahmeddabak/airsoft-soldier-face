// Raw OLED test: forces all pixels on (0xA5), works on SSD1306 and SH1106.
// Toggles all-on / normal every 2 s and reports I2C ACK status on serial.
#include <Wire.h>

const uint8_t ADDR = 0x3C;

uint8_t cmd(uint8_t c) {
  Wire.beginTransmission(ADDR);
  Wire.write(0x00);  // control byte: command
  Wire.write(c);
  return Wire.endTransmission();
}

void setup() {
  pinMode(16, OUTPUT);
  digitalWrite(16, HIGH);  // USB-side LED off
  Serial.begin(115200);
  delay(1500);
  Wire.begin(4, 5);

  const uint8_t init[] = {
    0xAE,              // display off
    0xD5, 0x80,        // clock
    0xA8, 0x3F,        // multiplex 64
    0xD3, 0x00,        // offset
    0x40,              // start line
    0x8D, 0x14,        // SSD1306 charge pump on
    0xAD, 0x8B,        // SH1106 DC-DC on (harmless on SSD1306)
    0xA1, 0xC8,        // segment remap / COM scan
    0xDA, 0x12,        // COM pins
    0x81, 0xFF,        // max contrast
    0xD9, 0xF1,        // precharge
    0xDB, 0x40,        // VCOM detect
    0xA6,              // normal (not inverted)
    0xA5,              // ENTIRE DISPLAY ON (ignores RAM)
    0xAF               // display on
  };
  int errors = 0;
  for (uint8_t c : init) if (cmd(c) != 0) errors++;
  Serial.printf("\nInit sent, %d NACKs\n", errors);
}

void loop() {
  static bool allOn = true;
  allOn = !allOn;
  uint8_t r = cmd(allOn ? 0xA5 : 0xA4);
  Serial.printf("%s  (I2C result %u)\n", allOn ? "ALL PIXELS ON" : "normal (RAM)", r);
  delay(2000);
}
