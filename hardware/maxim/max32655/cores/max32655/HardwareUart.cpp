/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"
#include "HardwareUart.h"

UartClass Serial(MXC_UART0, UART0_IRQn);
UartClass Serial1(MXC_UART1, UART1_IRQn);
UartClass Serial2(MXC_UART2, UART2_IRQn);
UartClass Serial3(MXC_UART3, UART3_IRQn);

extern "C" {
void UART0_IRQHandler(void) { Serial.IrqHandler(); }
void UART1_IRQHandler(void) { Serial1.IrqHandler(); }
void UART2_IRQHandler(void) { Serial2.IrqHandler(); }
void UART3_IRQHandler(void) { Serial3.IrqHandler(); }
}

UartClass::UartClass(mxc_uart_regs_t *uartRegs, IRQn_Type irq)
    : _uart(uartRegs), _irq(irq), _initialized(false), _rxHead(0), _rxTail(0)
{
}

void UartClass::begin(unsigned long baud)
{
    begin(baud, SERIAL_8N1);
}

void UartClass::begin(unsigned long baud, uint16_t config)
{
    if (_initialized) {
        end();
    }

    _rxHead = 0;
    _rxTail = 0;

    mxc_uart_clock_t clk = (_uart == MXC_UART3 || baud <= 9600UL) ? MXC_UART_IBRO_CLK : MXC_UART_APB_CLK;
    if (MXC_UART_Init(_uart, (unsigned int)baud, clk) != E_NO_ERROR) {
        return;
    }

    int data_bits = 8;
    switch (config & 0x06U) {
    case 0x00U: data_bits = 5; break;
    case 0x02U: data_bits = 6; break;
    case 0x04U: data_bits = 7; break;
    case 0x06U:
    default:    data_bits = 8; break;
    }
    MXC_UART_SetDataSize(_uart, data_bits);

    mxc_uart_stop_t stop_bits = (config & 0x08U) ? MXC_UART_STOP_2 : MXC_UART_STOP_1;
    MXC_UART_SetStopBits(_uart, stop_bits);

    mxc_uart_parity_t parity = MXC_UART_PARITY_DISABLE;
    if ((config & 0x30U) == 0x20U) {
        parity = MXC_UART_PARITY_EVEN_0;
    } else if ((config & 0x30U) == 0x30U) {
        parity = MXC_UART_PARITY_ODD_0;
    }
    MXC_UART_SetParity(_uart, parity);

    MXC_UART_SetRXThreshold(_uart, 1);
    MXC_UART_ClearRXFIFO(_uart);
    MXC_UART_ClearFlags(_uart, 0xFFFFFFFFUL);
    MXC_UART_EnableInt(_uart, MXC_F_UART_INT_EN_RX_THD);

    NVIC_ClearPendingIRQ(_irq);
    NVIC_SetPriority(_irq, 2);
    NVIC_EnableIRQ(_irq);

    _initialized = true;
}

void UartClass::end()
{
    if (!_initialized) {
        return;
    }
    flush();
    NVIC_DisableIRQ(_irq);
    MXC_UART_DisableInt(_uart, 0xFFFFFFFFUL);
    MXC_UART_Shutdown(_uart);
    _rxHead = 0;
    _rxTail = 0;
    _initialized = false;
}

void UartClass::IrqHandler(void)
{
    unsigned int flags = MXC_UART_GetFlags(_uart);
    MXC_UART_ClearFlags(_uart, flags);

    while (MXC_UART_GetRXFIFOAvailable(_uart) > 0) {
        int ch = MXC_UART_ReadCharacterRaw(_uart);
        if (ch < 0) {
            break;
        }
        uint16_t nextHead = (uint16_t)((_rxHead + 1U) % UART_RX_BUFFER_SIZE);
        if (nextHead != _rxTail) {
            _rxBuf[_rxHead] = (uint8_t)ch;
            _rxHead = nextHead;
        }
    }
}

int UartClass::available(void)
{
    return (int)((UART_RX_BUFFER_SIZE + _rxHead - _rxTail) % UART_RX_BUFFER_SIZE);
}

int UartClass::availableForWrite(void)
{
    if (!_initialized) {
        return 0;
    }
    return (int)MXC_UART_GetTXFIFOAvailable(_uart);
}

int UartClass::peek(void)
{
    if (_rxHead == _rxTail) {
        return -1;
    }
    return _rxBuf[_rxTail];
}

int UartClass::read(void)
{
    if (_rxHead == _rxTail) {
        return -1;
    }
    uint8_t c = _rxBuf[_rxTail];
    _rxTail = (uint16_t)((_rxTail + 1U) % UART_RX_BUFFER_SIZE);
    return (int)c;
}

void UartClass::flush(void)
{
    if (!_initialized) {
        return;
    }
    while (MXC_UART_GetActive(_uart) == E_BUSY) {}
}

size_t UartClass::write(uint8_t c)
{
    if (!_initialized) {
        return 0;
    }
    if (MXC_UART_WriteCharacter(_uart, c) != E_NO_ERROR) {
        setWriteError();
        return 0;
    }
    return 1;
}
