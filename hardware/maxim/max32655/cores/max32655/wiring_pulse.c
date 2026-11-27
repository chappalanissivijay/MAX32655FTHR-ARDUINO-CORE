/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"

unsigned long pulseIn(uint32_t pin, uint8_t state, unsigned long timeout)
{
    if (pin >= PINS_COUNT) {
        return 0;
    }

    unsigned long startMicros = micros();

    while (digitalRead(pin) == state) {
        if ((micros() - startMicros) >= timeout) {
            return 0;
        }
    }

    while (digitalRead(pin) != state) {
        if ((micros() - startMicros) >= timeout) {
            return 0;
        }
    }

    unsigned long pulseStart = micros();
    while (digitalRead(pin) == state) {
        if ((micros() - startMicros) >= timeout) {
            return 0;
        }
    }

    return micros() - pulseStart;
}

unsigned long pulseInLong(uint32_t pin, uint8_t state, unsigned long timeout)
{
    return pulseIn(pin, state, timeout);
}
