/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"
#include "mxc_delay.h"

static volatile unsigned long _millis_count = 0;
static volatile int _systick_ready = 0;

/* MSDK async delay state backed by DWT->CYCCNT */
static volatile int _mxc_async_active = 0;
static uint32_t _mxc_async_start = 0;
static uint32_t _mxc_async_ticks = 0;
static mxc_delay_complete_t _mxc_async_cb = NULL;

static inline void dwt_ensure_init(void)
{
    if (!(CoreDebug->DEMCR & CoreDebug_DEMCR_TRCENA_Msk)) {
        CoreDebug->DEMCR |= CoreDebug_DEMCR_TRCENA_Msk;
    }
    if (!(DWT->CTRL & DWT_CTRL_CYCCNTENA_Msk)) {
        DWT->CYCCNT = 0;
        DWT->CTRL |= DWT_CTRL_CYCCNTENA_Msk;
    }
}

void SysTick_Handler(void)
{
    _millis_count++;
}

void init(void)
{
    dwt_ensure_init();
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

    dwt_ensure_init();
    uint32_t cycles_per_us = SystemCoreClock / 1000000UL;
    if (cycles_per_us == 0) {
        cycles_per_us = 1;
    }

    while (us > 1000U) {
        uint32_t start = DWT->CYCCNT;
        uint32_t wait_cycles = 1000U * cycles_per_us;
        while ((uint32_t)(DWT->CYCCNT - start) < wait_cycles) {}
        us -= 1000U;
    }

    uint32_t start = DWT->CYCCNT;
    uint32_t wait_cycles = (uint32_t)us * cycles_per_us;
    while ((uint32_t)(DWT->CYCCNT - start) < wait_cycles) {}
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

    dwt_ensure_init();
    _mxc_async_cb = callback;
    if (us == 0) {
        if (_mxc_async_cb != NULL) {
            mxc_delay_complete_t cb = _mxc_async_cb;
            _mxc_async_cb = NULL;
            cb(E_NO_ERROR);
        }
        return E_NO_ERROR;
    }

    uint32_t cycles_per_us = SystemCoreClock / 1000000UL;
    if (cycles_per_us == 0) {
        cycles_per_us = 1;
    }

    _mxc_async_start = DWT->CYCCNT;
    _mxc_async_ticks = us * cycles_per_us;
    _mxc_async_active = 1;
    return E_NO_ERROR;
}

int MXC_DelayCheck(void)
{
    if (!_mxc_async_active) {
        return E_NO_ERROR;
    }

    if ((uint32_t)(DWT->CYCCNT - _mxc_async_start) >= _mxc_async_ticks) {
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
