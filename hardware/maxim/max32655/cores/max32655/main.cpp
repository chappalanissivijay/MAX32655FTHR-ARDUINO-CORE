/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#define ARDUINO_MAIN
#include "Arduino.h"

int main(void)
{
    init();
    initVariant();

    setup();

    for (;;) {
        loop();
        if (serialEventRun) {
            serialEventRun();
        }
    }

    return 0;
}
