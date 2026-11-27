/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"
#include "gpio.h"

static voidFuncPtr _pin_callbacks[PINS_COUNT] = { NULL };

static void gpio_dispatch_cb(void *cbdata)
{
    uint32_t pin = (uint32_t)(uintptr_t)cbdata;
    if (pin < PINS_COUNT && _pin_callbacks[pin] != NULL) {
        _pin_callbacks[pin]();
    }
}

void GPIO0_IRQHandler(void)
{
    MXC_GPIO_Handler(0);
}

void GPIO1_IRQHandler(void)
{
    MXC_GPIO_Handler(1);
}

void GPIO2_IRQHandler(void)
{
    MXC_GPIO_Handler(2);
}

void GPIOWAKE_IRQHandler(void)
{
    uint32_t flags = MXC_GPIO_GetFlags(MXC_GPIO3);
    MXC_GPIO_ClearFlags(MXC_GPIO3, flags);
    if ((flags & MXC_GPIO_PIN_0) && _pin_callbacks[P3_0] != NULL) {
        _pin_callbacks[P3_0]();
    }
    if ((flags & MXC_GPIO_PIN_1) && _pin_callbacks[P3_1] != NULL) {
        _pin_callbacks[P3_1]();
    }
}

void attachInterrupt(uint32_t pin, voidFuncPtr userFunc, int mode)
{
    if (pin >= PINS_COUNT || userFunc == NULL) {
        return;
    }

    const PinDescription *desc = &g_APinDescription[pin];
    mxc_gpio_cfg_t cfg;
    cfg.port = desc->port;
    cfg.mask = desc->mask;
    cfg.func = MXC_GPIO_FUNC_IN;
    cfg.pad = MXC_GPIO_PAD_NONE;
    cfg.vssel = (desc->port == MXC_GPIO3) ? MXC_GPIO_VSSEL_VDDIOH : MXC_GPIO_VSSEL_VDDIO;
    cfg.drvstr = MXC_GPIO_DRVSTR_0;

    mxc_gpio_int_pol_t pol;
    switch (mode) {
    case LOW:
        pol = MXC_GPIO_INT_LOW;
        break;
    case HIGH:
        pol = MXC_GPIO_INT_HIGH;
        break;
    case RISING:
        pol = MXC_GPIO_INT_RISING;
        break;
    case FALLING:
        pol = MXC_GPIO_INT_FALLING;
        break;
    case CHANGE:
    default:
        pol = MXC_GPIO_INT_BOTH;
        break;
    }

    _pin_callbacks[pin] = userFunc;

    if (desc->port == MXC_GPIO3) {
        MXC_GPIO_IntConfig(&cfg, MXC_GPIO_INT_BOTH);
        MXC_GPIO_ClearFlags(MXC_GPIO3, desc->mask);
        MXC_GPIO_EnableInt(MXC_GPIO3, desc->mask);
        NVIC_EnableIRQ(GPIOWAKE_IRQn);
        return;
    }

    MXC_GPIO_RegisterCallback(&cfg, gpio_dispatch_cb, (void *)(uintptr_t)pin);
    MXC_GPIO_IntConfig(&cfg, pol);
    MXC_GPIO_ClearFlags(desc->port, desc->mask);
    MXC_GPIO_EnableInt(desc->port, desc->mask);
    NVIC_EnableIRQ(MXC_GPIO_GET_IRQ(desc->portIdx));
}

void detachInterrupt(uint32_t pin)
{
    if (pin >= PINS_COUNT) {
        return;
    }

    const PinDescription *desc = &g_APinDescription[pin];
    mxc_gpio_cfg_t cfg;
    cfg.port = desc->port;
    cfg.mask = desc->mask;
    cfg.func = MXC_GPIO_FUNC_IN;
    cfg.pad = MXC_GPIO_PAD_NONE;
    cfg.vssel = (desc->port == MXC_GPIO3) ? MXC_GPIO_VSSEL_VDDIOH : MXC_GPIO_VSSEL_VDDIO;
    cfg.drvstr = MXC_GPIO_DRVSTR_0;

    MXC_GPIO_DisableInt(desc->port, desc->mask);
    if (desc->port != MXC_GPIO3) {
        MXC_GPIO_RegisterCallback(&cfg, NULL, NULL);
    }
    _pin_callbacks[pin] = NULL;
}
