// Alternates SSD1306 and SH1106 drivers every 4 s; each draws its own name.
// Whichever shows clean, correctly placed text is the right chip.
#include <Wire.h>
#include <U8g2lib.h>

// args: rotation, reset, SCL, SDA
U8G2_SSD1306_128X64_NONAME_F_HW_I2C ssd(U8G2_R2, U8X8_PIN_NONE, 5, 4);
U8G2_SH1106_128X64_NONAME_F_HW_I2C  sh (U8G2_R2, U8X8_PIN_NONE, 5, 4);

void show(U8G2 &d, const char *name) {
  d.begin();
  d.clearBuffer();
  d.setFont(u8g2_font_ncenB14_tr);
  d.drawStr(0, 20, name);
  d.setFont(u8g2_font_6x10_tr);
  d.drawStr(0, 40, "If this is clean,");
  d.drawStr(0, 52, "this is your chip");
  d.drawFrame(0, 0, 128, 64);
  d.sendBuffer();
  Serial.printf("Showing: %s\n", name);
}

void setup() {
  pinMode(16, OUTPUT);
  digitalWrite(16, HIGH);  // USB-side LED off
  Serial.begin(115200);
}

void loop() {
  show(ssd, "SSD1306");
  delay(4000);
  show(sh, "SH1106");
  delay(4000);
}
