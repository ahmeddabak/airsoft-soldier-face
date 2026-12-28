// Calibration grid: 8 columns (A-H, 16 px each) x 8 rows (0-7, 8 px each).
// Read the top-left and bottom-right labels you can fully see through the window.
#include <Wire.h>
#include <U8g2lib.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R2, U8X8_PIN_NONE, 5, 4);

void setup() {
  pinMode(16, OUTPUT);
  digitalWrite(16, HIGH);
  oled.begin();
  oled.clearBuffer();
  oled.setFont(u8g2_font_5x7_tr);
  char label[3] = {0, 0, 0};
  for (int r = 0; r < 8; r++) {
    for (int c = 0; c < 8; c++) {
      label[0] = 'A' + c;
      label[1] = '0' + r;
      oled.drawStr(c * 16 + 3, r * 8 + 7, label);
    }
  }
  oled.sendBuffer();
}

void loop() {}
