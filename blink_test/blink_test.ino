// NodeMCU has two active-low LEDs:
//   GPIO2  (D4) - on the ESP-12 module
//   GPIO16 (D0) - on the board, near the USB port
// Blink the USB-side LED 5 times, then turn both fully off.
const uint8_t LED_MODULE = 2;
const uint8_t LED_BOARD  = 16;

void setup() {
  pinMode(LED_MODULE, OUTPUT);
  pinMode(LED_BOARD, OUTPUT);
  digitalWrite(LED_MODULE, HIGH);
  for (int i = 0; i < 5; i++) {
    digitalWrite(LED_BOARD, LOW);   // on
    delay(300);
    digitalWrite(LED_BOARD, HIGH);  // off
    delay(300);
  }
}

void loop() {}
