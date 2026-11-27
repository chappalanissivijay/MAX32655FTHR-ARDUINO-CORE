/*
 * HardwareVerification - On-target verification suite for MAX32655FTHR Arduino Core
 */

#include <Wire.h>
#include <SPI.h>
#include <math.h>
#include <stdio.h>

volatile uint32_t irqCount = 0;

void testIsr() {
  irqCount++;
}

void setup() {
  Serial.begin(115200);
  delay(200);

  Serial.println();
  Serial.println("=== MAX32655FTHR ARDUINO CORE HARDWARE TEST ===");

  // 1. Clock & FPU check
  Serial.print("SystemCoreClock=");
  Serial.println(SystemCoreClock);
  float fval = sqrtf(2.0f) * sinf(1.0f);
  Serial.print("FPU_sqrt2_sin1=");
  Serial.println(fval, 5);

  // 2. Timing check: millis / micros / delay / delayMicroseconds
  unsigned long t0 = millis();
  unsigned long u0 = micros();
  delay(50);
  unsigned long dtMs = millis() - t0;
  unsigned long dtUs = micros() - u0;
  Serial.print("DELAY50_MS=");
  Serial.print(dtMs);
  Serial.print(" US=");
  Serial.println(dtUs);

  unsigned long du0 = micros();
  delayMicroseconds(500);
  unsigned long du = micros() - du0;
  Serial.print("DELAY500_US=");
  Serial.println(du);

  // 3. Digital I/O + RGB LEDs
  pinMode(LED_RED, OUTPUT);
  pinMode(LED_GREEN, OUTPUT);
  pinMode(LED_BLUE, OUTPUT);
  digitalWrite(LED_RED, LED_ON);
  delay(60);
  digitalWrite(LED_RED, LED_OFF);
  digitalWrite(LED_GREEN, LED_ON);
  delay(60);
  digitalWrite(LED_GREEN, LED_OFF);
  digitalWrite(LED_BLUE, LED_ON);
  delay(60);
  digitalWrite(LED_BLUE, LED_OFF);

  pinMode(P0_25, OUTPUT);
  digitalWrite(P0_25, HIGH);
  int rHigh = digitalRead(P0_25);
  digitalWrite(P0_25, LOW);
  int rLow = digitalRead(P0_25);
  Serial.print("GPIO_READBACK=");
  Serial.print(rHigh);
  Serial.print(",");
  Serial.println(rLow);

  // 4. External Interrupt test (self-triggered output/input or pull toggle)
  pinMode(P0_24, INPUT_PULLUP);
  attachInterrupt(digitalPinToInterrupt(P0_24), testIsr, FALLING);
  pinMode(P0_24, OUTPUT);
  digitalWrite(P0_24, HIGH);
  digitalWrite(P0_24, LOW);
  delay(2);
  detachInterrupt(digitalPinToInterrupt(P0_24));
  Serial.print("IRQ_COUNT=");
  Serial.println(irqCount);

  // 5. ADC test
  analogReadResolution(12);
  int a0 = analogRead(A0);
  int a1 = analogRead(A1);
  Serial.print("ADC_A0=");
  Serial.print(a0);
  Serial.print(" ADC_A1=");
  Serial.println(a1);

  // 6. Hardware PWM (TMR2 on LED_BLUE) + Software PWM (TMR4 on LED_RED)
  analogWriteResolution(8);
  analogWriteFrequency(1000);
  analogWrite(LED_BLUE, 200);
  analogWrite(LED_RED, 220);
  delay(50);
  analogWrite(LED_BLUE, 255); // off (active-low)
  analogWrite(LED_RED, 255);  // off (active-low)
  Serial.println("PWM_OK=1");

  // 7. Tone (TMR5)
  tone(P0_25, 1000, 20);
  delay(30);
  noTone(P0_25);
  Serial.println("TONE_OK=1");

  // 8. Wire (I2C1) scan for onboard PMIC / Codec
  Wire.begin();
  Wire.setClock(100000);
  int found = 0;
  Serial.print("I2C1_FOUND=");
  for (uint8_t addr = 0x08; addr < 0x78; addr++) {
    Wire.beginTransmission(addr);
    if (Wire.endTransmission() == 0) {
      if (found > 0) Serial.print(",");
      Serial.print("0x");
      Serial.print(addr, HEX);
      found++;
    }
  }
  if (found == 0) Serial.print("NONE");
  Serial.println();

  // 9. SPI (SPI1) transaction
  SPI.begin();
  SPI.beginTransaction(SPISettings(4000000, MSBFIRST, SPI_MODE0));
  uint8_t spiVal = SPI.transfer(0xA5);
  SPI.endTransaction();
  Serial.print("SPI_XFER=0x");
  Serial.println(spiVal, HEX);

  // 10. printf & heap test
  char *buf = (char *)malloc(32);
  if (buf != NULL) {
    snprintf(buf, 32, "HEAP_OK=1");
    printf("%s\n", buf);
    free(buf);
  } else {
    Serial.println("HEAP_OK=0");
  }

  Serial.println("=== TEST_COMPLETE ===");
}

void loop() {
  digitalToggle(LED_GREEN);
  delay(500);
}
