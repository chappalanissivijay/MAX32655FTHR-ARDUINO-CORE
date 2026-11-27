/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"
#include "mxc_delay.h"

static volatile unsigned long _millis_count = 0;
static volatile int _systick_ready = 0;

/* MSDK async delay state */
static volatile int _mxc_async_active = 0;
static unsigned long _mxc_async_start_us = 0;
static uint32_t _mxc_async_us = 0;
static uint32_t _mxc_async_poll_iters = 0;
static mxc_delay_complete_t _mxc_async_cb = NULL;

void SysTick_Handler(void)
{
    _millis_count++;
}

void init(void)
{
    SystemCoreClockUpdate();
    SysTick_Config(SystemCoreClock / 1000UL);
    NVIC_SetPriority(SysTick_IRQn, 3);
    _systick_ready = 1;
}

unsigned long millis(void)
{
    return _millis_count;
}

unsigned long micros(void)
{
    if (!_systick_ready) {
        return 0;
    }

    uint32_t primask = __get_PRIMASK();
    __disable_irq();

    unsigned long m = _millis_count;
    uint32_t ticks = SysTick->VAL;
    uint32_t load = SysTick->LOAD;

    if (SCB->ICSR & SCB_ICSR_PENDSTSET_Msk) {
        m++;
        ticks = SysTick->VAL;
    }

    if (!primask) {
        __enable_irq();
    }

    if (load == 0) {
        return m * 1000UL;
    }

    uint32_t elapsed_ticks = load - ticks;
    uint32_t us_in_ms = (uint32_t)(((uint64_t)elapsed_ticks * 1000ULL) / (uint64_t)(load + 1UL));
    return (m * 1000UL) + us_in_ms;
}

void delay(unsigned long ms)
{
    if (ms == 0) {
        yield();
        return;
    }

    if (!_systick_ready) {
        while (ms--) {
            delayMicroseconds(1000U);
        }
        return;
    }

    unsigned long start = millis();
    while ((millis() - start) < ms) {
        yield();
    }
}

void delayMicroseconds(unsigned int us)
{
    if (us == 0) {
        return;
    }

    if (_systick_ready && ((SysTick->CTRL & SysTick_CTRL_ENABLE_Msk) != 0) && (__get_IPSR() == 0)) {
        unsigned long start = micros();
        while ((unsigned long)(micros() - start) < (unsigned long)us) {}
        return;
    }

    /* Cycle-counted fallback inside ISRs or before SysTick init */
    uint32_t cycles_per_us = SystemCoreClock / 1000000UL;
    if (cycles_per_us == 0) {
        cycles_per_us = 1;
    }

    if (_systick_ready) {
        uint32_t load = SysTick->LOAD + 1UL;
        uint32_t prev = SysTick->VAL;
        uint64_t target_ticks = (uint64_t)us * (uint64_t)cycles_per_us;
        uint64_t elapsed = 0;
        while (elapsed < target_ticks) {
            uint32_t cur = SysTick->VAL;
            if (cur <= prev) {
                elapsed += (prev - cur);
            } else {
                elapsed += (prev + (load - cur));
            }
            prev = cur;
        }
        return;
    }

    volatile uint32_t loops = (us * cycles_per_us) / 4U;
    if (loops == 0) {
        loops = 1;
    }
    while (loops--) {
        __NOP();
    }
}

/* Override MSDK mxc_delay functions without altering SysTick configuration */
int MXC_Delay(uint32_t us)
{
    delayMicroseconds((unsigned int)us);
    return E_NO_ERROR;
}

int MXC_DelayAsync(uint32_t us, mxc_delay_complete_t callback)
{
    if (_mxc_async_active) {
        return E_BUSY;
    }

    _mxc_async_cb = callback;
    if (us == 0) {
        if (_mxc_async_cb != NULL) {
            mxc_delay_complete_t cb = _mxc_async_cb;
            _mxc_async_cb = NULL;
            cb(E_NO_ERROR);
        }
        return E_NO_ERROR;
    }

    _mxc_async_us = us;
    _mxc_async_start_us = micros();
    _mxc_async_poll_iters = (us * (SystemCoreClock / 1000000UL)) / 8U + 1000U;
    _mxc_async_active = 1;
    return E_NO_ERROR;
}

int MXC_DelayCheck(void)
{
    if (!_mxc_async_active) {
        return E_NO_ERROR;
    }

    bool done = false;
    if (_systick_ready) {
        if ((unsigned long)(micros() - _mxc_async_start_us) >= _mxc_async_us) {
            done = true;
        }
    } else {
        if (_mxc_async_poll_iters > 0) {
            _mxc_async_poll_iters--;
        } else {
            done = true;
        }
    }

    if (done) {
        mxc_delay_complete_t cb = _mxc_async_cb;
        _mxc_async_cb = NULL;
        _mxc_async_active = 0;
        if (cb != NULL) {
            cb(E_NO_ERROR);
        }
        return E_NO_ERROR;
    }

    return E_BUSY;
}

void MXC_DelayAbort(void)
{
    mxc_delay_complete_t cb = _mxc_async_cb;
    _mxc_async_cb = NULL;
    _mxc_async_active = 0;
    if (cb != NULL) {
        cb(E_ABORT);
    }
}

void MXC_DelayHandler(void)
{
    (void)MXC_DelayCheck();
}
