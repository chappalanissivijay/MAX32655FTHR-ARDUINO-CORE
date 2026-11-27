/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#ifndef Arduino_h
#define Arduino_h

#include <stdint.h>
#include <stdbool.h>
#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "avr/pgmspace.h"
#include "binary.h"
#include "itoa.h"
#include "dtostrf.h"
#include "mxc_device.h"
#include "mxc_sys.h"

#ifdef __cplusplus
extern "C" {
#endif

#define HIGH 0x1
#define LOW  0x0

#define INPUT            0x0
#define OUTPUT           0x1
#define INPUT_PULLUP     0x2
#define INPUT_PULLDOWN   0x3
#define OUTPUT_OPENDRAIN 0x4

#define PI         3.1415926535897932384626433832795
#define HALF_PI    1.5707963267948966192313216916398
#define TWO_PI     6.283185307179586476925286766559
#define DEG_TO_RAD 0.017453292519943295769236907684886
#define RAD_TO_DEG 57.295779513082320876798154814105
#define EULER      2.718281828459045235360287471352

#define SERIAL  0x0
#define DISPLAY 0x1

#define LSBFIRST 0
#define MSBFIRST 1

#define CHANGE  2
#define FALLING 3
#define RISING  4

#define DEFAULT  0
#define INTERNAL 1
#define EXTERNAL 2

typedef bool boolean;
typedef uint8_t byte;
typedef uint16_t word;

#ifndef min
#define min(a, b) ((a) < (b) ? (a) : (b))
#endif
#ifndef max
#define max(a, b) ((a) > (b) ? (a) : (b))
#endif
#ifndef __cplusplus
#ifndef abs
#define abs(x) ((x) > 0 ? (x) : -(x))
#endif
#ifndef round
#define round(x) ((x) >= 0 ? (long)((x) + 0.5) : (long)((x) - 0.5))
#endif
#endif

#define constrain(amt, low, high) ((amt) < (low) ? (low) : ((amt) > (high) ? (high) : (amt)))
#define radians(deg)              ((deg) * DEG_TO_RAD)
#define degrees(rad)              ((rad) * RAD_TO_DEG)
#define sq(x)                     ((x) * (x))

#define lowByte(w)  ((uint8_t)((w) & 0xff))
#define highByte(w) ((uint8_t)((w) >> 8))

#define bitRead(value, bit)            (((value) >> (bit)) & 0x01)
#define bitSet(value, bit)             ((value) |= (1UL << (bit)))
#define bitClear(value, bit)           ((value) &= ~(1UL << (bit)))
#define bitToggle(value, bit)          ((value) ^= (1UL << (bit)))
#define bitWrite(value, bit, bitvalue) ((bitvalue) ? bitSet(value, bit) : bitClear(value, bit))
#define bit(b)                         (1UL << (b))

#define interrupts()   __enable_irq()
#define noInterrupts() __disable_irq()

#define clockCyclesPerMicrosecond()  (SystemCoreClock / 1000000L)
#define clockCyclesToMicroseconds(a) ((a) / clockCyclesPerMicrosecond())
#define microsecondsToClockCycles(a) ((a) * clockCyclesPerMicrosecond())

typedef void (*voidFuncPtr)(void);

void init(void);
void yield(void);

unsigned long millis(void);
unsigned long micros(void);
void delay(unsigned long ms);
void delayMicroseconds(unsigned int us);

void pinMode(uint32_t pin, uint32_t mode);
void digitalWrite(uint32_t pin, uint32_t val);
int digitalRead(uint32_t pin);
void digitalToggle(uint32_t pin);

int analogRead(uint32_t pin);
void analogReference(uint8_t mode);
void analogReadResolution(int res);
void analogWrite(uint32_t pin, int value);
void analogWriteResolution(int res);
void analogWriteFrequency(uint32_t freq);

void shiftOut(uint32_t dataPin, uint32_t clockPin, uint8_t bitOrder, uint8_t val);
uint8_t shiftIn(uint32_t dataPin, uint32_t clockPin, uint8_t bitOrder);
unsigned long pulseIn(uint32_t pin, uint8_t state, unsigned long timeout);
unsigned long pulseInLong(uint32_t pin, uint8_t state, unsigned long timeout);

void attachInterrupt(uint32_t interruptNum, voidFuncPtr userFunc, int mode);
void detachInterrupt(uint32_t interruptNum);

void setup(void);
void loop(void);

#ifdef __cplusplus
} // extern "C"

#include "WCharacter.h"
#include "WString.h"
#include "HardwareSerial.h"
#include "HardwareUart.h"

void tone(uint32_t pin, unsigned int frequency, unsigned long duration = 0);
void noTone(uint32_t pin);

long random(long max);
long random(long min, long max);
void randomSeed(unsigned long seed);
long map(long x, long in_min, long in_max, long out_min, long out_max);

uint16_t makeWord(uint16_t w);
uint16_t makeWord(byte h, byte l);
#define word(...) makeWord(__VA_ARGS__)

unsigned long pulseIn(uint32_t pin, uint8_t state, unsigned long timeout = 1000000L);
unsigned long pulseInLong(uint32_t pin, uint8_t state, unsigned long timeout = 1000000L);

#endif /* __cplusplus */

#include "pins_arduino.h"
#include "variant.h"

#endif /* Arduino_h */
