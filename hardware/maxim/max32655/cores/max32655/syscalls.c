/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include <errno.h>
#include <sys/stat.h>
#include <unistd.h>
#include "uart.h"

extern int _write(int file, char *ptr, int len);

int _close(int file)
{
    (void)file;
    return -1;
}

int _fstat(int file, struct stat *st)
{
    (void)file;
    st->st_mode = S_IFCHR;
    return 0;
}

int _isatty(int file)
{
    (void)file;
    return 1;
}

int _lseek(int file, int ptr, int dir)
{
    (void)file;
    (void)ptr;
    (void)dir;
    return 0;
}

int _read(int file, char *ptr, int len)
{
    (void)file;
    (void)ptr;
    (void)len;
    return 0;
}

int _write(int file, char *ptr, int len)
{
    if (file != STDOUT_FILENO && file != STDERR_FILENO) {
        errno = EBADF;
        return -1;
    }

    for (int i = 0; i < len; i++) {
        if (ptr[i] == '\n') {
            MXC_UART_WriteCharacter(MXC_UART0, '\r');
        }
        MXC_UART_WriteCharacter(MXC_UART0, (uint8_t)ptr[i]);
    }
    return len;
}

void _exit(int status)
{
    (void)status;
    while (1) {}
}
