# Airsoft soldier face

Animated face for a PLA-printed airsoft soldier, shown on a 0.96" 128x64 SSD1306 OLED and driven by an ESP8266 (NodeMCU).

## Wiring

| Display | ESP8266    |
|---------|------------|
| VCC     | 3V3        |
| GND     | GND        |
| SCL     | D1 (GPIO5) |
| SDA     | D2 (GPIO4) |

The display is mounted upside down (`U8G2_R2`). The bottom 8 pixel rows and a few left columns sit under the plastic, so the face is laid out within about x 5..127, y 0..55.

## Sketches

- `soldier_face/`: the main animation. Moods: neutral, focused, scanning, suspicious, happy, surprised, shouting, wink and sleepy.
- `i2c_scan/`: scans several SDA/SCL pin pairs for I2C devices.
- `oled_grid/`: labelled grid for finding the visible window area.
- `oled_rawtest/`: raw commands that turn all pixels on, to check the panel.
- `oled_chiptest/`: alternates SSD1306 and SH1106 drivers.
- `oled_status/`: reads the controller status byte.
- `blink_test/`: blinks the onboard LEDs and turns them off.
- `oled_hello/`: Adafruit SSD1306 "Hello!" test.

## Build and upload

Requires the ESP8266 board package (`https://arduino.esp8266.com/stable/package_esp8266com_index.json`) and the U8g2 library.

```
arduino-cli compile --fqbn esp8266:esp8266:nodemcuv2 --upload -p COM3 soldier_face
```
