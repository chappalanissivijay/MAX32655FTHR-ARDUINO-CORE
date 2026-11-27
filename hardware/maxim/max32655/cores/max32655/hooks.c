/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"

static void __empty(void) {}
void yield(void) __attribute__((weak, alias("__empty")));
