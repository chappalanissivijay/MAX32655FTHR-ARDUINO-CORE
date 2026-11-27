/*
 * CoreSelfTest - Exercises Arduino Core APIs on MAX32655FTHR (Arm Cortex-M4F)
 */

#include <Wire.h>
#include <SPI.h>

volatile uint32_t buttonCount = 0;

void onButtonPress() {
  buttonCount++;
}

void setup() {
  Serial.begin(115200);
  Serial1.begin(9600);

  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  pinMode(PIN_BUTTON1, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(PIN_BUTTON1), onButtonPress, FALLING);

  Wire.begin();
  SPI.begin();

  analogReadResolution(12);
  analogWriteResolution(8);
  analogWriteFrequency(1000);

  Serial.println("MAX32655FTHR CoreSelfTest ready");
}

void loop() {
  int adc0 = analogRead(A0);
  float volts = (adc0 * 1.22f) / 4095.0f;

  // Hardware PWM on LED_BLUE (P0.26 / TMR2) & software PWM on LED_RED (P0.18)
  analogWrite(LED_BLUE, (adc0 >> 4) & 0xFF);
  analogWrite(LED_RED, 64);

  Wire.beginTransmission(0x28); // MAX20303 PMIC on I2C1
  uint8_t i2cStatus = Wire.endTransmission();

  SPI.beginTransaction(SPISettings(4000000, MSBFIRST, SPI_MODE0));
  uint8_t spiRx = SPI.transfer(0xA5);
  SPI.endTransaction();

  String msg = "A0=" + String(adc0) + " V=" + String(volts, 3) +
               " I2C=" + String(i2cStatus) + " SPI=0x" + String(spiRx, HEX) +
               " BTN=" + String(buttonCount) + " t=" + String(millis());
  Serial.println(msg);

  tone(P0_24, 440, 50);
  delay(500);
  noTone(P0_24);
}
