/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#ifndef _SPI_H_INCLUDED
#define _SPI_H_INCLUDED

#include <Arduino.h>
#include "mxc_spi.h"

#define SPI_HAS_TRANSACTION 1
#define SPI_HAS_EXTENDED_CS_PIN_HANDLING 0

#define SPI_MODE0 0x00
#define SPI_MODE1 0x01
#define SPI_MODE2 0x02
#define SPI_MODE3 0x03

#define SPI_CLOCK_DIV2   2
#define SPI_CLOCK_DIV4   4
#define SPI_CLOCK_DIV8   8
#define SPI_CLOCK_DIV16  16
#define SPI_CLOCK_DIV32  32
#define SPI_CLOCK_DIV64  64
#define SPI_CLOCK_DIV128 128

class SPISettings {
public:
    SPISettings(uint32_t clock, uint8_t bitOrder, uint8_t dataMode)
        : _clock(clock), _bitOrder(bitOrder), _dataMode(dataMode) {}
    SPISettings()
        : _clock(4000000UL), _bitOrder(MSBFIRST), _dataMode(SPI_MODE0) {}

private:
    uint32_t _clock;
    uint8_t _bitOrder;
    uint8_t _dataMode;
    friend class SPIClass;
};

class SPIClass {
public:
    explicit SPIClass(mxc_spi_regs_t *spi);

    void begin();
    void end();

    void beginTransaction(SPISettings settings);
    void endTransaction(void);

    uint8_t transfer(uint8_t data);
    uint16_t transfer16(uint16_t data);
    void transfer(void *buf, size_t count);

    void setBitOrder(uint8_t bitOrder);
    void setDataMode(uint8_t dataMode);
    void setClockDivider(uint8_t divider);

    void usingInterrupt(int interruptNumber) { (void)interruptNumber; }
    void notUsingInterrupt(int interruptNumber) { (void)interruptNumber; }
    void attachInterrupt() {}
    void detachInterrupt() {}

private:
    mxc_spi_regs_t *_spi;
    bool _initialized;
    uint32_t _clock;
    uint8_t _bitOrder;
    uint8_t _dataMode;

    void applySettings();
    static uint8_t reverseBits(uint8_t b);
};

extern SPIClass SPI;
extern SPIClass SPI0;

#endif
