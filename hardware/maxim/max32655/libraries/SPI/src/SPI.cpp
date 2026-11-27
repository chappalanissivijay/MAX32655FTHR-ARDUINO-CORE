/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "SPI.h"

SPIClass SPI(MXC_SPI1);
SPIClass SPI0(MXC_SPI0);

SPIClass::SPIClass(mxc_spi_regs_t *spi)
    : _spi(spi),
      _initialized(false),
      _clock(4000000UL),
      _bitOrder(MSBFIRST),
      _dataMode(SPI_MODE0)
{
}

uint8_t SPIClass::reverseBits(uint8_t b)
{
    b = (uint8_t)(((b & 0xF0U) >> 4) | ((b & 0x0FU) << 4));
    b = (uint8_t)(((b & 0xCCU) >> 2) | ((b & 0x33U) << 2));
    b = (uint8_t)(((b & 0xAAU) >> 1) | ((b & 0x55U) << 1));
    return b;
}

void SPIClass::begin()
{
    if (_initialized) {
        return;
    }

    mxc_spi_pins_t pins;
    pins.clock = true;
    pins.miso = true;
    pins.mosi = true;
    pins.ss0 = false;
    pins.ss1 = false;
    pins.ss2 = false;
    pins.sdio2 = false;
    pins.sdio3 = false;
    pins.vddioh = false;

    if (MXC_SPI_Init(_spi, 1, 0, 0, 0, (unsigned int)_clock, pins) == E_NO_ERROR) {
        MXC_SPI_SetDataSize(_spi, 8);
        MXC_SPI_SetWidth(_spi, SPI_WIDTH_STANDARD);
        _initialized = true;
        applySettings();
    }
}

void SPIClass::end()
{
    if (!_initialized) {
        return;
    }
    MXC_SPI_Shutdown(_spi);
    _initialized = false;
}

void SPIClass::applySettings()
{
    if (!_initialized) {
        return;
    }

    mxc_spi_mode_t mode = SPI_MODE_0;
    switch (_dataMode) {
    case SPI_MODE1: mode = SPI_MODE_1; break;
    case SPI_MODE2: mode = SPI_MODE_2; break;
    case SPI_MODE3: mode = SPI_MODE_3; break;
    case SPI_MODE0:
    default:        mode = SPI_MODE_0; break;
    }

    MXC_SPI_SetMode(_spi, mode);
    MXC_SPI_SetFrequency(_spi, (unsigned int)_clock);
    MXC_SPI_SetDataSize(_spi, 8);
}

void SPIClass::beginTransaction(SPISettings settings)
{
    if (!_initialized) {
        begin();
    }
    _clock = settings._clock;
    _bitOrder = settings._bitOrder;
    _dataMode = settings._dataMode;
    applySettings();
}

void SPIClass::endTransaction(void)
{
}

void SPIClass::setBitOrder(uint8_t bitOrder)
{
    _bitOrder = bitOrder;
}

void SPIClass::setDataMode(uint8_t dataMode)
{
    _dataMode = dataMode;
    applySettings();
}

void SPIClass::setClockDivider(uint8_t divider)
{
    if (divider == 0) {
        divider = 4;
    }
    _clock = SystemCoreClock / divider;
    applySettings();
}

uint8_t SPIClass::transfer(uint8_t data)
{
    if (!_initialized) {
        begin();
    }

    uint8_t tx = (_bitOrder == LSBFIRST) ? reverseBits(data) : data;
    uint8_t rx = 0;

    mxc_spi_req_t req;
    req.spi = _spi;
    req.ssIdx = 0;
    req.ssDeassert = 1;
    req.txData = &tx;
    req.rxData = &rx;
    req.txLen = 1;
    req.rxLen = 1;
    req.txCnt = 0;
    req.rxCnt = 0;
    req.completeCB = nullptr;

    MXC_SPI_MasterTransaction(&req);

    return (_bitOrder == LSBFIRST) ? reverseBits(rx) : rx;
}

uint16_t SPIClass::transfer16(uint16_t data)
{
    union {
        uint16_t val;
        struct {
            uint8_t lsb;
            uint8_t msb;
        };
    } in, out;

    in.val = data;
    if (_bitOrder == LSBFIRST) {
        out.lsb = transfer(in.lsb);
        out.msb = transfer(in.msb);
    } else {
        out.msb = transfer(in.msb);
        out.lsb = transfer(in.lsb);
    }
    return out.val;
}

void SPIClass::transfer(void *buf, size_t count)
{
    if (buf == nullptr || count == 0) {
        return;
    }
    if (!_initialized) {
        begin();
    }

    uint8_t *bytes = static_cast<uint8_t *>(buf);
    if (_bitOrder == LSBFIRST) {
        for (size_t i = 0; i < count; i++) {
            bytes[i] = reverseBits(bytes[i]);
        }
    }

    mxc_spi_req_t req;
    req.spi = _spi;
    req.ssIdx = 0;
    req.ssDeassert = 1;
    req.txData = bytes;
    req.rxData = bytes;
    req.txLen = (uint32_t)count;
    req.rxLen = (uint32_t)count;
    req.txCnt = 0;
    req.rxCnt = 0;
    req.completeCB = nullptr;

    MXC_SPI_MasterTransaction(&req);

    if (_bitOrder == LSBFIRST) {
        for (size_t i = 0; i < count; i++) {
            bytes[i] = reverseBits(bytes[i]);
        }
    }
}
