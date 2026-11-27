/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#ifndef _PINS_ARDUINO_H_
#define _PINS_ARDUINO_H_

#include <stdint.h>
#include "variant.h"

/* Port-pin canonical aliases */
#define P0_0  (0u)
#define P0_1  (1u)
#define P0_2  (2u)
#define P0_3  (3u)
#define P0_4  (4u)
#define P0_5  (5u)
#define P0_6  (6u)
#define P0_7  (7u)
#define P0_8  (8u)
#define P0_9  (9u)
#define P0_10 (10u)
#define P0_11 (11u)
#define P0_12 (12u)
#define P0_13 (13u)
#define P0_14 (14u)
#define P0_15 (15u)
#define P0_16 (16u)
#define P0_17 (17u)
#define P0_18 (18u)
#define P0_19 (19u)
#define P0_20 (20u)
#define P0_21 (21u)
#define P0_22 (22u)
#define P0_23 (23u)
#define P0_24 (24u)
#define P0_25 (25u)
#define P0_26 (26u)
#define P0_27 (27u)
#define P0_28 (28u)
#define P0_29 (29u)
#define P0_30 (30u)
#define P0_31 (31u)

#define P1_0  (32u)
#define P1_1  (33u)
#define P1_2  (34u)
#define P1_3  (35u)
#define P1_4  (36u)
#define P1_5  (37u)
#define P1_6  (38u)
#define P1_7  (39u)
#define P1_8  (40u)
#define P1_9  (41u)

#define P2_0  (42u)
#define P2_1  (43u)
#define P2_2  (44u)
#define P2_3  (45u)
#define P2_4  (46u)
#define P2_5  (47u)
#define P2_6  (48u)
#define P2_7  (49u)

#define P3_0  (50u)
#define P3_1  (51u)

/* Analog Pins (AIN0..AIN7 -> P2.0..P2.7) */
#define PIN_A0 P2_0
#define PIN_A1 P2_1
#define PIN_A2 P2_2
#define PIN_A3 P2_3
#define PIN_A4 P2_4
#define PIN_A5 P2_5
#define PIN_A6 P2_6
#define PIN_A7 P2_7

static const uint8_t A0 = PIN_A0;
static const uint8_t A1 = PIN_A1;
static const uint8_t A2 = PIN_A2;
static const uint8_t A3 = PIN_A3;
static const uint8_t A4 = PIN_A4;
static const uint8_t A5 = PIN_A5;
static const uint8_t A6 = PIN_A6;
static const uint8_t A7 = PIN_A7;

/* Digital Pin Aliases */
static const uint8_t D0  = P0_0;
static const uint8_t D1  = P0_1;
static const uint8_t D2  = P0_2;
static const uint8_t D3  = P0_3;
static const uint8_t D4  = P0_4;
static const uint8_t D5  = P0_5;
static const uint8_t D6  = P0_6;
static const uint8_t D7  = P0_7;
static const uint8_t D8  = P0_8;
static const uint8_t D9  = P0_9;
static const uint8_t D10 = P0_10;
static const uint8_t D11 = P0_11;
static const uint8_t D12 = P0_12;
static const uint8_t D13 = P0_13;
static const uint8_t D14 = P0_14;
static const uint8_t D15 = P0_15;
static const uint8_t D16 = P0_16;
static const uint8_t D17 = P0_17;
static const uint8_t D18 = P0_18;
static const uint8_t D19 = P0_19;
static const uint8_t D20 = P0_20;
static const uint8_t D21 = P0_21;
static const uint8_t D22 = P0_22;
static const uint8_t D23 = P0_23;
static const uint8_t D24 = P0_24;
static const uint8_t D25 = P0_25;
static const uint8_t D26 = P0_26;
static const uint8_t D27 = P0_27;
static const uint8_t D28 = P0_28;
static const uint8_t D29 = P0_29;
static const uint8_t D30 = P0_30;
static const uint8_t D31 = P0_31;

/* On-board RGB LED (Active-Low on MAX32655FTHR) */
#define LED_RED     P0_18
#define LED_GREEN   P0_19
#define LED_BLUE    P0_26
#define PIN_LED     LED_RED
#define LED_BUILTIN PIN_LED
#ifndef LED_ON
#define LED_ON      0
#endif
#ifndef LED_OFF
#define LED_OFF     1
#endif

/* On-board User Pushbuttons (Active-Low) */
#define PIN_BUTTON1 P0_2
#define PIN_BUTTON2 P0_3
#define PIN_BUTTON3 P3_1
#define SW2         PIN_BUTTON1
#define SW3         PIN_BUTTON2
#define SW4         PIN_BUTTON3

/* Primary Serial (DAPLink Virtual COM on UART0) */
#define PIN_SERIAL_RX P0_0
#define PIN_SERIAL_TX P0_1

/* Secondary Serial Ports */
#define PIN_SERIAL1_RX P0_12
#define PIN_SERIAL1_TX P0_13
#define PIN_SERIAL2_RX P1_0
#define PIN_SERIAL2_TX P1_1
#define PIN_SERIAL3_RX P2_6
#define PIN_SERIAL3_TX P2_7

/* Primary I2C (Feather SDA/SCL + MAX20303 PMIC + MAX9867 Audio on I2C1) */
#define PIN_WIRE_SCL P0_16
#define PIN_WIRE_SDA P0_17
static const uint8_t SDA = PIN_WIRE_SDA;
static const uint8_t SCL = PIN_WIRE_SCL;
#define WIRE_INTERFACES_COUNT 3

/* Primary SPI (Feather SPI on SPI1) */
#define PIN_SPI_SS   P0_20
#define PIN_SPI_MOSI P0_21
#define PIN_SPI_MISO P0_22
#define PIN_SPI_SCK  P0_23
static const uint8_t SS   = PIN_SPI_SS;
static const uint8_t MOSI = PIN_SPI_MOSI;
static const uint8_t MISO = PIN_SPI_MISO;
static const uint8_t SCK  = PIN_SPI_SCK;
#define SPI_INTERFACES_COUNT 2

/* On-board SD Card / QSPI SPI0 pins */
#define PIN_SD_SS    P0_4
#define PIN_SD_PWR   P0_15

/* Arduino pin query macros */
#define digitalPinToPort(P)        (g_APinDescription[P].port)
#define digitalPinToBitMask(P)     (g_APinDescription[P].mask)
#define portOutputRegister(port)   (&(port)->out)
#define portInputRegister(port)    (&(port)->in)
#define digitalPinToInterrupt(P)   ((P) < PINS_COUNT ? (int)(P) : -1)
#define digitalPinHasPWM(P)        ((P) < PINS_COUNT)
#define analogInputToDigitalPin(p) (((p) < 8) ? (PIN_A0 + (p)) : -1)

#define SERIAL_PORT_MONITOR        Serial
#define SERIAL_PORT_HARDWARE       Serial
#define SERIAL_PORT_HARDWARE1      Serial1
#define SERIAL_PORT_HARDWARE2      Serial2
#define SERIAL_PORT_HARDWARE3      Serial3

#endif /* _PINS_ARDUINO_H_ */
