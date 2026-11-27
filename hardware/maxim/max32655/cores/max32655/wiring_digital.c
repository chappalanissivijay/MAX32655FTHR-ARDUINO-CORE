/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"
#include "gpio.h"

void pinMode(uint32_t pin, uint32_t mode)
{
    if (pin >= PINS_COUNT) {
        return;
    }

    const PinDescription *desc = &g_APinDescription[pin];
    mxc_gpio_cfg_t cfg;
    cfg.port = desc->port;
    cfg.mask = desc->mask;
    cfg.vssel = (desc->port == MXC_GPIO3) ? MXC_GPIO_VSSEL_VDDIOH : MXC_GPIO_VSSEL_VDDIO;
    cfg.drvstr = MXC_GPIO_DRVSTR_0;

    switch (mode) {
    case OUTPUT:
    case OUTPUT_OPENDRAIN:
        cfg.func = MXC_GPIO_FUNC_OUT;
        cfg.pad = MXC_GPIO_PAD_NONE;
        break;
    case INPUT_PULLUP:
        cfg.func = MXC_GPIO_FUNC_IN;
        cfg.pad = MXC_GPIO_PAD_PULL_UP;
        break;
    case INPUT_PULLDOWN:
        cfg.func = MXC_GPIO_FUNC_IN;
        cfg.pad = MXC_GPIO_PAD_PULL_DOWN;
        break;
    case INPUT:
    default:
        cfg.func = MXC_GPIO_FUNC_IN;
        cfg.pad = MXC_GPIO_PAD_NONE;
        break;
    }

    MXC_GPIO_Config(&cfg);
}

void digitalWrite(uint32_t pin, uint32_t val)
{
    if (pin >= PINS_COUNT) {
        return;
    }

    const PinDescription *desc = &g_APinDescription[pin];
    if (val) {
        MXC_GPIO_OutSet(desc->port, desc->mask);
    } else {
        MXC_GPIO_OutClr(desc->port, desc->mask);
    }
}

int digitalRead(uint32_t pin)
{
    if (pin >= PINS_COUNT) {
        return LOW;
    }

    const PinDescription *desc = &g_APinDescription[pin];
    return (MXC_GPIO_InGet(desc->port, desc->mask) != 0) ? HIGH : LOW;
}

void digitalToggle(uint32_t pin)
{
    if (pin >= PINS_COUNT) {
        return;
    }

    const PinDescription *desc = &g_APinDescription[pin];
    MXC_GPIO_OutToggle(desc->port, desc->mask);
}
