/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include <stdlib.h>
#include <stdint.h>
#include "Arduino.h"

void randomSeed(unsigned long seed)
{
    if (seed != 0) {
        srand((unsigned int)seed);
    }
}

long random(long howbig)
{
    if (howbig <= 0) {
        return 0;
    }
    return rand() % howbig;
}

long random(long howsmall, long howbig)
{
    if (howsmall >= howbig) {
        return howsmall;
    }
    long diff = howbig - howsmall;
    return random(diff) + howsmall;
}

long map(long x, long in_min, long in_max, long out_min, long out_max)
{
    return (x - in_min) * (out_max - out_min) / (in_max - in_min) + out_min;
}

uint16_t makeWord(uint16_t w)
{
    return w;
}

uint16_t makeWord(byte h, byte l)
{
    return (uint16_t)((h << 8) | l);
}
