/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"
#include "adc.h"
#include "tmr.h"
#include "gpio.h"
#include "mxc_sys.h"

static int _adc_initialized = 0;
static int _read_resolution = 10;
static uint8_t _analog_reference = DEFAULT;

static int _write_resolution = 8;
static uint32_t _pwm_frequency = 1000;

/* Hardware PWM tracking for TMR0..TMR3 */
static int8_t _hw_pwm_pin[4] = { -1, -1, -1, -1 };
static mxc_tmr_regs_t *const _hw_timers[4] = { MXC_TMR0, MXC_TMR1, MXC_TMR2, MXC_TMR3 };

/* Software PWM fallback via TMR4 for any non-hardware-PWM pin */
#define MAX_SW_PWM_PINS 16
#define SW_PWM_STEPS    255

typedef struct {
    int16_t pin;
    uint16_t duty;
    mxc_gpio_regs_t *port;
    uint32_t mask;
} SwPwmChannel;

static SwPwmChannel _sw_pwm[MAX_SW_PWM_PINS];
static uint8_t _sw_pwm_count = 0;
static volatile uint16_t _sw_pwm_tick = 0;
static uint8_t _sw_pwm_running = 0;

void analogReadResolution(int res)
{
    if (res < 1) {
        res = 1;
    } else if (res > 16) {
        res = 16;
    }
    _read_resolution = res;
}

void analogReference(uint8_t mode)
{
    _analog_reference = mode;
}

static void adc_ensure_init(void)
{
    if (_adc_initialized) {
        return;
    }
    if (MXC_ADC_Init() == E_NO_ERROR) {
        MXC_ADC_SetExtScale(MXC_ADC_SCALE_1);
        _adc_initialized = 1;
    }
}

static uint32_t scale_adc_reading(uint32_t val, int from_bits, int to_bits)
{
    if (from_bits == to_bits) {
        return val;
    }
    if (to_bits > from_bits) {
        return val << (to_bits - from_bits);
    }
    return val >> (from_bits - to_bits);
}

int analogRead(uint32_t pin)
{
    int ch = -1;

    if (pin < 8U) {
        ch = (int)pin;
    } else if (pin < PINS_COUNT) {
        ch = g_APinDescription[pin].adcChannel;
    }

    if (ch < 0 || ch > 7) {
        return 0;
    }

    adc_ensure_init();

    int raw = MXC_ADC_StartConversion((mxc_adc_chsel_t)ch);
    if (raw == E_OVERFLOW) {
        raw = 1023;
    } else if (raw < 0) {
        return 0;
    }

    if (raw > 1023) {
        raw = 1023;
    }

    return (int)scale_adc_reading((uint32_t)raw, 10, _read_resolution);
}

void analogWriteResolution(int res)
{
    if (res < 1) {
        res = 1;
    } else if (res > 16) {
        res = 16;
    }
    _write_resolution = res;
}

void analogWriteFrequency(uint32_t freq)
{
    if (freq < 1) {
        freq = 1;
    } else if (freq > 1000000UL) {
        freq = 1000000UL;
    }
    _pwm_frequency = freq;
}

static void sw_pwm_stop_pin(uint32_t pin)
{
    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    for (uint8_t i = 0; i < _sw_pwm_count; i++) {
        if ((uint32_t)_sw_pwm[i].pin == pin) {
            for (uint8_t j = i; j + 1 < _sw_pwm_count; j++) {
                _sw_pwm[j] = _sw_pwm[j + 1];
            }
            _sw_pwm_count--;
            break;
        }
    }

    if (_sw_pwm_count == 0 && _sw_pwm_running) {
        MXC_TMR_Stop(MXC_TMR4);
        MXC_TMR_DisableInt(MXC_TMR4);
        NVIC_DisableIRQ(TMR4_IRQn);
        MXC_TMR_Shutdown(MXC_TMR4);
        _sw_pwm_running = 0;
    }

    if (!primask) {
        __enable_irq();
    }
}

void TMR4_IRQHandler(void)
{
    MXC_TMR_ClearFlags(MXC_TMR4);

    uint16_t step = _sw_pwm_tick + 1;
    if (step >= SW_PWM_STEPS) {
        step = 0;
    }
    _sw_pwm_tick = step;

    for (uint8_t i = 0; i < _sw_pwm_count; i++) {
        if (step < _sw_pwm[i].duty) {
            MXC_GPIO_OutSet(_sw_pwm[i].port, _sw_pwm[i].mask);
        } else {
            MXC_GPIO_OutClr(_sw_pwm[i].port, _sw_pwm[i].mask);
        }
    }
}

static void sw_pwm_start_or_update(uint32_t pin, uint16_t duty_255)
{
    const PinDescription *desc = &g_APinDescription[pin];

    pinMode(pin, OUTPUT);

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    int found = -1;
    for (uint8_t i = 0; i < _sw_pwm_count; i++) {
        if ((uint32_t)_sw_pwm[i].pin == pin) {
            found = i;
            break;
        }
    }

    if (found >= 0) {
        _sw_pwm[found].duty = duty_255;
    } else if (_sw_pwm_count < MAX_SW_PWM_PINS) {
        _sw_pwm[_sw_pwm_count].pin = (int16_t)pin;
        _sw_pwm[_sw_pwm_count].duty = duty_255;
        _sw_pwm[_sw_pwm_count].port = desc->port;
        _sw_pwm[_sw_pwm_count].mask = desc->mask;
        _sw_pwm_count++;
    }

    if (!_sw_pwm_running && _sw_pwm_count > 0) {
        mxc_tmr_cfg_t tmr;
        /* ~200 Hz * 255 steps = 51 kHz tick on IBRO (7.3728 MHz) */
        uint32_t tick_hz = 200UL * SW_PWM_STEPS;
        uint32_t period = MXC_TMR_GetPeriod(MXC_TMR4, MXC_TMR_IBRO_CLK, 1, tick_hz);
        if (period < 10) {
            period = 10;
        }

        MXC_TMR_Shutdown(MXC_TMR4);
        tmr.pres = TMR_PRES_1;
        tmr.mode = TMR_MODE_CONTINUOUS;
        tmr.bitMode = TMR_BIT_MODE_32;
        tmr.clock = MXC_TMR_IBRO_CLK;
        tmr.cmp_cnt = period;
        tmr.pol = 0;

        if (MXC_TMR_Init(MXC_TMR4, &tmr, false) == E_NO_ERROR) {
            MXC_TMR_ClearFlags(MXC_TMR4);
            MXC_TMR_EnableInt(MXC_TMR4);
            NVIC_SetPriority(TMR4_IRQn, 2);
            NVIC_EnableIRQ(TMR4_IRQn);
            MXC_TMR_Start(MXC_TMR4);
            _sw_pwm_running = 1;
        }
    }

    if (!primask) {
        __enable_irq();
    }
}

static void hw_pwm_stop_if_active(uint32_t pin)
{
    for (int i = 0; i < 4; i++) {
        if (_hw_pwm_pin[i] == (int8_t)pin) {
            MXC_TMR_Stop(_hw_timers[i]);
            MXC_TMR_Shutdown(_hw_timers[i]);
            _hw_pwm_pin[i] = -1;
        }
    }
}

void analogWrite(uint32_t pin, int value)
{
    if (pin >= PINS_COUNT) {
        return;
    }

    uint32_t max_val = (1UL << _write_resolution) - 1UL;
    if (value <= 0) {
        hw_pwm_stop_if_active(pin);
        sw_pwm_stop_pin(pin);
        pinMode(pin, OUTPUT);
        digitalWrite(pin, LOW);
        return;
    }
    if ((uint32_t)value >= max_val) {
        hw_pwm_stop_if_active(pin);
        sw_pwm_stop_pin(pin);
        pinMode(pin, OUTPUT);
        digitalWrite(pin, HIGH);
        return;
    }

    const PinDescription *desc = &g_APinDescription[pin];
    int8_t tmr_idx = desc->pwmTimer;

    if (tmr_idx >= 0 && tmr_idx < 4 && (_hw_pwm_pin[tmr_idx] == -1 || _hw_pwm_pin[tmr_idx] == (int8_t)pin)) {
        mxc_tmr_regs_t *tmr = _hw_timers[tmr_idx];
        uint32_t periodTicks = MXC_TMR_GetPeriod(tmr, MXC_TMR_APB_CLK, 1, _pwm_frequency);
        if (periodTicks < 2) {
            periodTicks = 2;
        }
        uint32_t dutyTicks = (uint32_t)(((uint64_t)periodTicks * (uint64_t)value) / (uint64_t)max_val);
        if (dutyTicks == 0) {
            dutyTicks = 1;
        } else if (dutyTicks >= periodTicks) {
            dutyTicks = periodTicks - 1;
        }

        if (_hw_pwm_pin[tmr_idx] != (int8_t)pin) {
            mxc_gpio_cfg_t gpio_cfg;
            gpio_cfg.port = desc->port;
            gpio_cfg.mask = desc->mask;
            gpio_cfg.func = (mxc_gpio_func_t)desc->pwmAltFunc;
            gpio_cfg.pad = MXC_GPIO_PAD_NONE;
            gpio_cfg.vssel = MXC_GPIO_VSSEL_VDDIO;
            gpio_cfg.drvstr = MXC_GPIO_DRVSTR_0;
            MXC_GPIO_Config(&gpio_cfg);

            MXC_TMR_Shutdown(tmr);
            mxc_tmr_cfg_t cfg;
            cfg.pres = TMR_PRES_1;
            cfg.mode = TMR_MODE_PWM;
            cfg.bitMode = TMR_BIT_MODE_32;
            cfg.clock = MXC_TMR_APB_CLK;
            cfg.cmp_cnt = periodTicks;
            cfg.pol = 1;

            if (MXC_TMR_Init(tmr, &cfg, false) != E_NO_ERROR) {
                return;
            }
            MXC_TMR_SetPWM(tmr, dutyTicks);
            MXC_TMR_Start(tmr);
            _hw_pwm_pin[tmr_idx] = (int8_t)pin;
        } else {
            MXC_TMR_SetCompare(tmr, periodTicks);
            MXC_TMR_SetPWM(tmr, dutyTicks);
        }
        return;
    }

    uint16_t duty_255 = (uint16_t)(((uint64_t)value * SW_PWM_STEPS) / max_val);
    if (duty_255 == 0) {
        duty_255 = 1;
    }
    sw_pwm_start_or_update(pin, duty_255);
}
