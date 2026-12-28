// Animated soldier face for a 128x64 SSD1306 OLED (white on black).
// Wiring: SDA = D2 (GPIO4), SCL = D1 (GPIO5). Display is mounted upside down -> U8G2_R2.
#include <Wire.h>
#include <U8g2lib.h>

U8G2_SSD1306_128X64_NONAME_F_HW_I2C oled(U8G2_R2, U8X8_PIN_NONE, 5, 4);

// ---- Layout ----
// Visible window through the plastic is roughly x 5..127, y 0..55
// (bottom 8 rows and a few left columns are hidden).
const int FACE_X  = 66;   // horizontal centre of the face
const int EYE_W   = 28;
const int EYE_H   = 26;
const int EYE_L_X = FACE_X - 28;  // left eye centre
const int EYE_R_X = FACE_X + 28;  // right eye centre
const int EYE_Y   = 20;
const int MOUTH_Y = 45;

enum Mood { NEUTRAL, FOCUSED, SCANNING, SUSPICIOUS, HAPPY, SURPRISED, SHOUT, WINK, SLEEPY };
Mood mood = NEUTRAL;

// Current (animated) and target values
float lookX = 0, lookY = 0, tLookX = 0, tLookY = 0;
float hL = EYE_H, hR = EYE_H, tHL = EYE_H, tHR = EYE_H;
float brow = 0, tBrow = 0;                          // 0 relaxed .. 1 angry
float happyL = 0, happyR = 0, tHappyL = 0, tHappyR = 0;  // 0 round .. 1 ^ arc

unsigned long nextMood = 0, nextLook = 0, nextBlink = 0, blinkEnd = 0;
bool doubleBlink = false;

float approach(float cur, float target, float k) { return cur + (target - cur) * k; }

// Sets targets for a mood and returns how long it should last (ms)
unsigned long setMood(Mood m) {
  mood = m;
  tBrow = 0; tHappyL = 0; tHappyR = 0; tHL = EYE_H; tHR = EYE_H;
  switch (m) {
    case NEUTRAL:
      return random(2500, 5000);
    case FOCUSED:
      tBrow = 1; tHL = tHR = 20;
      return random(2500, 5000);
    case SCANNING:
      tBrow = 0.7; tHL = tHR = 18;
      return random(3000, 5500);
    case SUSPICIOUS:
      tBrow = 0.4; tHR = 11;
      tLookX = random(2) ? 12 : -12; tLookY = 0;
      return random(2500, 4500);
    case HAPPY:
      tHappyL = tHappyR = 1;
      return random(2000, 3500);
    case SURPRISED:
      tHL = tHR = 30; tLookX = 0; tLookY = 0;
      return random(1500, 2500);
    case SHOUT:
      tBrow = 1; tHL = tHR = 22; tLookX = 0; tLookY = 0;
      return random(1500, 2500);
    case WINK:
      tHappyL = 1; tHR = 3;
      return 1300;
    case SLEEPY:
      tHL = tHR = 7; tLookY = 2;
      return random(4000, 6000);
  }
  return 3000;
}

Mood pickMood() {
  int r = random(100);
  if (r < 18) return NEUTRAL;
  if (r < 36) return FOCUSED;
  if (r < 52) return SCANNING;
  if (r < 64) return SUSPICIOUS;
  if (r < 74) return HAPPY;
  if (r < 83) return SURPRISED;
  if (r < 92) return SHOUT;
  if (r < 97) return WINK;
  return SLEEPY;
}

void drawEye(int cx, int cy, float h, float happy, bool isLeft) {
  int ih = max(2, (int)h);
  int x = cx - EYE_W / 2;
  int y = cy - ih / 2;
  int r = min(7, ih / 2 - 1);

  oled.setDrawColor(1);
  if (r >= 1) oled.drawRBox(x, y, EYE_W, ih, r);
  else        oled.drawBox(x, y, EYE_W, ih);

  oled.setDrawColor(0);
  // Angry brow: black triangle cutting the inner top corner
  int cut = (int)(brow * ih * 0.55f);
  if (cut > 1) {
    if (isLeft) oled.drawTriangle(x - 1, y - 1, x + EYE_W + 1, y - 1, x + EYE_W + 1, y + cut);
    else        oled.drawTriangle(x - 1, y - 1, x + EYE_W + 1, y - 1, x - 1, y + cut);
  }
  // Happy eye: black disc rising from below turns the eye into an arc
  if (happy > 0.05f) {
    int discY = cy + ih / 2 + 4 + (int)((1.0f - happy) * 20);
    oled.drawDisc(cx, discY, EYE_W / 2 + 4);
  }
  oled.setDrawColor(1);
}

void drawMouth(int mx, int my, unsigned long now) {
  switch (mood) {
    case NEUTRAL:
      oled.drawRBox(mx - 8, my - 1, 16, 3, 1);
      break;
    case FOCUSED:
    case SCANNING:  // grim, tight line
      oled.drawBox(mx - 11, my, 22, 2);
      break;
    case SUSPICIOUS:  // crooked smirk
      oled.drawLine(mx - 9, my + 1, mx + 9, my - 2);
      oled.drawLine(mx - 9, my + 2, mx + 9, my - 1);
      break;
    case HAPPY:  // grin
      oled.drawCircle(mx, my - 8, 8, U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
      oled.drawCircle(mx, my - 8, 9, U8G2_DRAW_LOWER_LEFT | U8G2_DRAW_LOWER_RIGHT);
      break;
    case WINK:  // half grin
      oled.drawCircle(mx, my - 7, 7, U8G2_DRAW_LOWER_RIGHT);
      oled.drawCircle(mx, my - 7, 8, U8G2_DRAW_LOWER_RIGHT);
      oled.drawBox(mx - 7, my, 8, 2);
      break;
    case SURPRISED:  // "O"
      oled.drawCircle(mx, my - 1, 4);
      oled.drawCircle(mx, my - 1, 3);
      break;
    case SHOUT: {  // yelling, mouth flapping
      int mh = 6 + (int)(4 * fabsf(sinf(now / 70.0f)));
      oled.drawRBox(mx - 9, my - 5, 18, mh, 3);
      break;
    }
    case SLEEPY:
      oled.drawBox(mx - 5, my, 10, 2);
      break;
  }
}

void drawZzz(unsigned long now) {
  oled.setFont(u8g2_font_6x10_tr);
  for (int i = 0; i < 2; i++) {
    int p = (now / 45 + i * 20) % 40;   // 0..39 rising phase
    int zx = 106 + p / 4;
    int zy = 22 - p / 3;
    oled.drawStr(zx, zy, "z");
  }
}

void setup() {
  pinMode(16, OUTPUT);
  digitalWrite(16, HIGH);  // keep the USB-side LED off
  randomSeed(analogRead(A0) ^ micros());
  oled.setBusClock(400000);
  oled.begin();
  oled.setContrast(255);
  unsigned long now = millis();
  nextMood  = now + 3000;
  nextLook  = now + 800;
  nextBlink = now + 1500;
}

void loop() {
  unsigned long now = millis();

  // Mood changes (with a blink on every switch)
  if (now >= nextMood) {
    Mood m = pickMood();
    if (m == mood) m = NEUTRAL;
    nextMood = now + setMood(m);
    nextLook = now + random(400, 1200);
    if (m != WINK && m != SLEEPY) { blinkEnd = now + 110; nextBlink = now + random(1500, 4000); }
  }

  // Eye movement
  if (mood == SCANNING) {
    tLookX = 13.0f * sinf(now / 550.0f);
    tLookY = 1.5f * sinf(now / 900.0f);
  } else if (now >= nextLook) {
    switch (mood) {
      case NEUTRAL:
      case HAPPY:
        tLookX = random(-12, 13); tLookY = random(-4, 5);
        if (random(4) == 0) { tLookX = 0; tLookY = 0; }
        nextLook = now + random(500, 1800);
        break;
      case FOCUSED:
      case SHOUT:
        tLookX = random(-4, 5); tLookY = random(-2, 3);
        nextLook = now + random(300, 900);
        break;
      case SUSPICIOUS:  // side-eye, occasionally flick to the other side
        if (random(3) == 0) tLookX = -tLookX;
        nextLook = now + random(800, 1500);
        break;
      default:
        nextLook = now + 1000;
        break;
    }
  }

  // Blinking
  if (mood != WINK && now >= nextBlink) {
    unsigned long len = (mood == SLEEPY) ? 400 : 110;
    blinkEnd = now + len;
    doubleBlink = !doubleBlink && random(4) == 0;
    nextBlink = doubleBlink ? now + len + 150 : now + random(1500, 4500);
  }
  bool blinking = now < blinkEnd;

  // Animate towards targets
  float eyeK = (mood == SLEEPY) ? 0.12f : 0.45f;
  lookX  = approach(lookX, tLookX, mood == SCANNING ? 0.35f : 0.28f);
  lookY  = approach(lookY, tLookY, 0.28f);
  hL     = approach(hL, blinking ? 2 : tHL, eyeK);
  hR     = approach(hR, blinking ? 2 : tHR, eyeK);
  brow   = approach(brow, tBrow, 0.25f);
  happyL = approach(happyL, tHappyL, 0.25f);
  happyR = approach(happyR, tHappyR, 0.25f);

  // Slow breathing bob, plus a shake when shouting
  int bob = (int)roundf(sinf(now / 800.0f) * 1.2f);
  int ox = (int)lookX, oy = (int)lookY + bob;
  int shake = (mood == SHOUT) ? random(-2, 3) : 0;

  // Draw frame
  oled.clearBuffer();
  drawEye(EYE_L_X + ox + shake, EYE_Y + oy, hL, happyL, true);
  drawEye(EYE_R_X + ox + shake, EYE_Y + oy, hR, happyR, false);
  drawMouth(FACE_X + ox / 2 + shake, MOUTH_Y + bob, now);
  if (mood == SLEEPY) drawZzz(now);
  oled.sendBuffer();

  delay(12);
}
