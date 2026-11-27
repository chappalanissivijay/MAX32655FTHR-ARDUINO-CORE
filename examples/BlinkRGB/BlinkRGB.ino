/*
 * BlinkRGB - MAX32655FTHR On-board RGB LED & Button Demo
 * Note: On-board RGB LEDs are active-low (LED_ON = LOW, LED_OFF = HIGH).
 */

void setup() {
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  pinMode(PIN_BUTTON1, INPUT_PULLUP);

  digitalWrite(LED_RED, LED_OFF);
  digitalWrite(LED_GREEN, LED_OFF);
  digitalWrite(LED_BLUE, LED_OFF);

  Serial.begin(115200);
  Serial.println("MAX32655FTHR BlinkRGB started!");
}

void loop() {
  const uint8_t leds[] = { LED_RED, LED_GREEN, LED_BLUE };
  for (uint8_t i = 0; i < 3; i++) {
    digitalWrite(leds[i], LED_ON);
    delay(digitalRead(PIN_BUTTON1) == LOW ? 100 : 400);
    digitalWrite(leds[i], LED_OFF);
  }
}
