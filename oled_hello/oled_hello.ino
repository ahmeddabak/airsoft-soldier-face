#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

#define OLED_ADDR 0x3C   // change to 0x3D if the scan reports that
#define OLED_HEIGHT 64   // change to 32 if text looks stretched / has missing lines

Adafruit_SSD1306 display(128, OLED_HEIGHT, &Wire, -1);

void setup() {
  Serial.begin(115200);
  pinMode(16, OUTPUT);
  digitalWrite(16, HIGH);  // keep the USB-side LED (GPIO16, active-low) off
  Wire.begin(4, 5);  // SDA = D2 (GPIO4), SCL = D1 (GPIO5)
  if (!display.begin(SSD1306_SWITCHCAPVCC, OLED_ADDR, true, false)) {
    Serial.println("Display init failed");
    return;
  }
  display.clearDisplay();
  display.setTextColor(SSD1306_WHITE);
  display.setTextSize(2);
  display.println("Hello!");
  display.display();
}

void loop() {}
