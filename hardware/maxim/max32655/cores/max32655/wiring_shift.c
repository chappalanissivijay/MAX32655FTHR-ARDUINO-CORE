/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"

uint8_t shiftIn(uint32_t dataPin, uint32_t clockPin, uint8_t bitOrder)
{
    uint8_t value = 0;

    for (uint8_t i = 0; i < 8; ++i) {
        digitalWrite(clockPin, HIGH);
        if (bitOrder == LSBFIRST) {
            value |= (uint8_t)(digitalRead(dataPin) << i);
        } else {
            value |= (uint8_t)(digitalRead(dataPin) << (7 - i));
        }
        digitalWrite(clockPin, LOW);
    }

    return value;
}

void shiftOut(uint32_t dataPin, uint32_t clockPin, uint8_t bitOrder, uint8_t val)
{
    for (uint8_t i = 0; i < 8; i++) {
        if (bitOrder == LSBFIRST) {
            digitalWrite(dataPin, !!(val & (1U << i)));
        } else {
            digitalWrite(dataPin, !!(val & (1U << (7U - i))));
        }
        digitalWrite(clockPin, HIGH);
        digitalWrite(clockPin, LOW);
    }
}
