/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include <stdlib.h>

extern "C" void __cxa_pure_virtual(void)
{
    while (1) {}
}

extern "C" void __cxa_deleted_virtual(void)
{
    while (1) {}
}

void *__dso_handle __attribute__((weak)) = nullptr;
