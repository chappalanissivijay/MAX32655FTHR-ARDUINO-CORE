/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#ifndef _VARIANT_MAX32655FTHR_H_
#define _VARIANT_MAX32655FTHR_H_

#include <stdint.h>
#include "mxc_device.h"
#include "gpio.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct _PinDescription {
    mxc_gpio_regs_t *port;
    uint32_t mask;
    uint8_t portIdx;
    uint8_t pinIdx;
    int8_t adcChannel;
    int8_t pwmTimer;
    uint8_t pwmAltFunc;
} PinDescription;

extern const PinDescription g_APinDescription[];

#define PINS_COUNT (52u)
#define NUM_DIGITAL_PINS (52u)
#define NUM_ANALOG_INPUTS (8u)

void initVariant(void);

#ifdef __cplusplus
}
#endif

#ifdef __cplusplus
#include "HardwareUart.h"
extern UartClass Serial;
extern UartClass Serial1;
extern UartClass Serial2;
extern UartClass Serial3;
#endif

#endif /* _VARIANT_MAX32655FTHR_H_ */
