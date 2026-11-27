/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#ifndef _HARDWARE_UART_H_
#define _HARDWARE_UART_H_

#include "HardwareSerial.h"
#include "uart.h"

#define UART_RX_BUFFER_SIZE 256

class UartClass : public HardwareSerial {
public:
    UartClass(mxc_uart_regs_t *uartRegs, IRQn_Type irq);

    void begin(unsigned long baud) override;
    void begin(unsigned long baud, uint16_t config) override;
    void end() override;

    int available(void) override;
    int availableForWrite(void) override;
    int peek(void) override;
    int read(void) override;
    void flush(void) override;
    size_t write(uint8_t c) override;
    using Print::write;
    operator bool() override { return _initialized; }

    void IrqHandler(void);

private:
    mxc_uart_regs_t *_uart;
    IRQn_Type _irq;
    bool _initialized;
    uint8_t _rxBuf[UART_RX_BUFFER_SIZE];
    volatile uint16_t _rxHead;
    volatile uint16_t _rxTail;
};

#endif /* _HARDWARE_UART_H_ */
