/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"
#include "tmr.h"

static volatile int32_t _tone_pin = -1;
static volatile uint32_t _tone_toggle_count = 0;

extern "C" void TMR5_IRQHandler(void)
{
    MXC_TMR_ClearFlags(MXC_TMR5);

    if (_tone_pin < 0) {
        return;
    }

    if (_tone_toggle_count != 0) {
        digitalToggle((uint32_t)_tone_pin);
        if (_tone_toggle_count > 0) {
            _tone_toggle_count--;
            if (_tone_toggle_count == 0) {
                noTone((uint32_t)_tone_pin);
            }
        }
    }
}

void tone(uint32_t pin, unsigned int frequency, unsigned long duration)
{
    if (pin >= PINS_COUNT || frequency == 0) {
        noTone(pin);
        return;
    }

    noTone(pin);
    pinMode(pin, OUTPUT);
    digitalWrite(pin, LOW);

    uint32_t toggle_freq = (uint32_t)frequency * 2UL;
    uint32_t period = MXC_TMR_GetPeriod(MXC_TMR5, MXC_TMR_IBRO_CLK, 1, toggle_freq);
    if (period < 4) {
        period = 4;
    }

    if (duration > 0) {
        uint64_t count = (2ULL * (uint64_t)frequency * (uint64_t)duration) / 1000ULL;
        _tone_toggle_count = (count > 0) ? (uint32_t)count : 1;
    } else {
        _tone_toggle_count = (uint32_t)-1;
    }

    _tone_pin = (int32_t)pin;

    mxc_tmr_cfg_t tmr;
    tmr.pres = TMR_PRES_1;
    tmr.mode = TMR_MODE_CONTINUOUS;
    tmr.bitMode = TMR_BIT_MODE_32;
    tmr.clock = MXC_TMR_IBRO_CLK;
    tmr.cmp_cnt = period;
    tmr.pol = 0;

    if (MXC_TMR_Init(MXC_TMR5, &tmr, false) == E_NO_ERROR) {
        MXC_TMR_ClearFlags(MXC_TMR5);
        MXC_TMR_EnableInt(MXC_TMR5);
        NVIC_SetPriority(TMR5_IRQn, 2);
        NVIC_EnableIRQ(TMR5_IRQn);
        MXC_TMR_Start(MXC_TMR5);
    }
}

void noTone(uint32_t pin)
{
    if (_tone_pin == (int32_t)pin || _tone_pin >= 0) {
        MXC_TMR_Stop(MXC_TMR5);
        MXC_TMR_DisableInt(MXC_TMR5);
        NVIC_DisableIRQ(TMR5_IRQn);
        MXC_TMR_Shutdown(MXC_TMR5);
        if (_tone_pin >= 0) {
            digitalWrite((uint32_t)_tone_pin, LOW);
        }
        _tone_pin = -1;
        _tone_toggle_count = 0;
    }
}
