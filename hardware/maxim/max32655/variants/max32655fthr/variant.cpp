/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"
#include "mxc_sys.h"
#include "gpio.h"

#define PIN_DESC_P0(n, adc, pwm, alt) \
    { MXC_GPIO0, (1UL << (n)), 0, (n), (adc), (pwm), (alt) }
#define PIN_DESC_P1(n, adc, pwm, alt) \
    { MXC_GPIO1, (1UL << (n)), 1, (n), (adc), (pwm), (alt) }
#define PIN_DESC_P2(n, adc, pwm, alt) \
    { MXC_GPIO2, (1UL << (n)), 2, (n), (adc), (pwm), (alt) }
#define PIN_DESC_P3(n, adc, pwm, alt) \
    { MXC_GPIO3, (1UL << (n)), 3, (n), (adc), (pwm), (alt) }

const PinDescription g_APinDescription[PINS_COUNT] = {
    /* Port 0: 0..31 */
    PIN_DESC_P0(0,  -1, -1, 0),                    /* P0.0  - UART0_RX */
    PIN_DESC_P0(1,  -1, -1, 0),                    /* P0.1  - UART0_TX */
    PIN_DESC_P0(2,  -1,  0, MXC_GPIO_FUNC_ALT1),   /* P0.2  - SW2 / TMR0 */
    PIN_DESC_P0(3,  -1, -1, 0),                    /* P0.3  - SW3 */
    PIN_DESC_P0(4,  -1, -1, 0),                    /* P0.4  - SPI0_SS0 (SD CS) */
    PIN_DESC_P0(5,  -1, -1, 0),                    /* P0.5  - SPI0_MOSI */
    PIN_DESC_P0(6,  -1, -1, 0),                    /* P0.6  - SPI0_MISO */
    PIN_DESC_P0(7,  -1, -1, 0),                    /* P0.7  - SPI0_SCK */
    PIN_DESC_P0(8,  -1, -1, 0),                    /* P0.8  - QSPI0_SDIO2 */
    PIN_DESC_P0(9,  -1, -1, 0),                    /* P0.9  - QSPI0_SDIO3 */
    PIN_DESC_P0(10, -1, -1, 0),                    /* P0.10 - I2C0_SCL */
    PIN_DESC_P0(11, -1, -1, 0),                    /* P0.11 - I2C0_SDA */
    PIN_DESC_P0(12, -1, -1, 0),                    /* P0.12 - UART1_RX */
    PIN_DESC_P0(13, -1, -1, 0),                    /* P0.13 - UART1_TX */
    PIN_DESC_P0(14, -1,  1, MXC_GPIO_FUNC_ALT1),   /* P0.14 - TMR1 */
    PIN_DESC_P0(15, -1, -1, 0),                    /* P0.15 - SD_PWR */
    PIN_DESC_P0(16, -1, -1, 0),                    /* P0.16 - I2C1_SCL */
    PIN_DESC_P0(17, -1, -1, 0),                    /* P0.17 - I2C1_SDA */
    PIN_DESC_P0(18, -1, -1, 0),                    /* P0.18 - LED_RED (PT0) */
    PIN_DESC_P0(19, -1, -1, 0),                    /* P0.19 - LED_GREEN (PT1) */
    PIN_DESC_P0(20, -1,  1, MXC_GPIO_FUNC_ALT2),   /* P0.20 - SPI1_SS0 / TMR1_MapB */
    PIN_DESC_P0(21, -1, -1, 0),                    /* P0.21 - SPI1_MOSI */
    PIN_DESC_P0(22, -1, -1, 0),                    /* P0.22 - SPI1_MISO */
    PIN_DESC_P0(23, -1, -1, 0),                    /* P0.23 - SPI1_SCK */
    PIN_DESC_P0(24, -1, -1, 0),                    /* P0.24 */
    PIN_DESC_P0(25, -1, -1, 0),                    /* P0.25 */
    PIN_DESC_P0(26, -1,  2, MXC_GPIO_FUNC_ALT1),   /* P0.26 - LED_BLUE / TMR2 */
    PIN_DESC_P0(27, -1, -1, 0),                    /* P0.27 */
    PIN_DESC_P0(28, -1, -1, 0),                    /* P0.28 */
    PIN_DESC_P0(29, -1, -1, 0),                    /* P0.29 */
    PIN_DESC_P0(30, -1, -1, 0),                    /* P0.30 - I2C2_SCL */
    PIN_DESC_P0(31, -1, -1, 0),                    /* P0.31 - I2C2_SDA */

    /* Port 1: 32..41 */
    PIN_DESC_P1(0, -1, -1, 0),                     /* P1.0 - UART2_RX */
    PIN_DESC_P1(1, -1, -1, 0),                     /* P1.1 - UART2_TX */
    PIN_DESC_P1(2, -1, -1, 0),                     /* P1.2 - I2S0 */
    PIN_DESC_P1(3, -1, -1, 0),                     /* P1.3 - I2S0 */
    PIN_DESC_P1(4, -1, -1, 0),                     /* P1.4 - I2S0 */
    PIN_DESC_P1(5, -1, -1, 0),                     /* P1.5 - I2S0 */
    PIN_DESC_P1(6, -1,  3, MXC_GPIO_FUNC_ALT1),    /* P1.6 - TMR3 */
    PIN_DESC_P1(7, -1, -1, 0),                     /* P1.7 */
    PIN_DESC_P1(8, -1, -1, 0),                     /* P1.8 */
    PIN_DESC_P1(9, -1, -1, 0),                     /* P1.9 */

    /* Port 2: 42..49 (ADC AIN0..AIN7) */
    PIN_DESC_P2(0, 0, -1, 0),                      /* P2.0 - A0 / AIN0 */
    PIN_DESC_P2(1, 1, -1, 0),                      /* P2.1 - A1 / AIN1 */
    PIN_DESC_P2(2, 2, -1, 0),                      /* P2.2 - A2 / AIN2 */
    PIN_DESC_P2(3, 3, -1, 0),                      /* P2.3 - A3 / AIN3 */
    PIN_DESC_P2(4, 4, -1, 0),                      /* P2.4 - A4 / AIN4 */
    PIN_DESC_P2(5, 5, -1, 0),                      /* P2.5 - A5 / AIN5 */
    PIN_DESC_P2(6, 6, -1, 0),                      /* P2.6 - A6 / AIN6 / UART3_RX */
    PIN_DESC_P2(7, 7, -1, 0),                      /* P2.7 - A7 / AIN7 / UART3_TX */

    /* Port 3: 50..51 */
    PIN_DESC_P3(0, -1, -1, 0),                     /* P3.0 */
    PIN_DESC_P3(1, -1, -1, 0)                      /* P3.1 - SW4 (Wakeup) */
};

extern "C" int Board_Init(void)
{
    MXC_SYS_ClockEnable(MXC_SYS_PERIPH_CLOCK_GPIO0);
    MXC_SYS_ClockEnable(MXC_SYS_PERIPH_CLOCK_GPIO1);
    MXC_SYS_ClockEnable(MXC_SYS_PERIPH_CLOCK_GPIO2);
    return E_NO_ERROR;
}

void initVariant(void)
{
    /* Turn off active-low onboard RGB LED at boot */
    pinMode(LED_RED, OUTPUT);
    digitalWrite(LED_RED, HIGH);
    pinMode(LED_GREEN, OUTPUT);
    digitalWrite(LED_GREEN, HIGH);
    pinMode(LED_BLUE, OUTPUT);
    digitalWrite(LED_BLUE, HIGH);
}
