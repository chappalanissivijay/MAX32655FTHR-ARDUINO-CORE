/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#include "Arduino.h"
#include "Wire.h"

TwoWire Wire(MXC_I2C1);
TwoWire Wire1(MXC_I2C2);
TwoWire Wire2(MXC_I2C0);

static int slave_cb_i2c0(mxc_i2c_regs_t *i2c, mxc_i2c_slave_event_t event, void *data)
{
    (void)i2c;
    Wire2._slaveHandler(event, data);
    return E_NO_ERROR;
}

static int slave_cb_i2c1(mxc_i2c_regs_t *i2c, mxc_i2c_slave_event_t event, void *data)
{
    (void)i2c;
    Wire._slaveHandler(event, data);
    return E_NO_ERROR;
}

static int slave_cb_i2c2(mxc_i2c_regs_t *i2c, mxc_i2c_slave_event_t event, void *data)
{
    (void)i2c;
    Wire1._slaveHandler(event, data);
    return E_NO_ERROR;
}

extern "C" {
void I2C0_IRQHandler(void) { MXC_I2C_AsyncHandler(MXC_I2C0); }
void I2C1_IRQHandler(void) { MXC_I2C_AsyncHandler(MXC_I2C1); }
void I2C2_IRQHandler(void) { MXC_I2C_AsyncHandler(MXC_I2C2); }
}

TwoWire::TwoWire(mxc_i2c_regs_t *i2c)
    : _i2c(i2c),
      _initialized(false),
      _isMaster(true),
      _clockFreq(100000UL),
      _txAddress(0),
      _txBufferLength(0),
      _transmitting(false),
      _rxBufferIndex(0),
      _rxBufferLength(0),
      _onReceiveCallback(nullptr),
      _onRequestCallback(nullptr)
{
}

void TwoWire::begin()
{
    if (_initialized) {
        end();
    }
    _isMaster = true;
    _rxBufferIndex = 0;
    _rxBufferLength = 0;
    _txBufferLength = 0;
    _transmitting = false;

    if (MXC_I2C_Init(_i2c, 1, 0) == E_NO_ERROR) {
        MXC_I2C_SetFrequency(_i2c, _clockFreq);
        _initialized = true;
    }
}

void TwoWire::begin(uint8_t address)
{
    if (_initialized) {
        end();
    }
    _isMaster = false;
    _rxBufferIndex = 0;
    _rxBufferLength = 0;
    _txBufferLength = 0;
    _transmitting = false;

    if (MXC_I2C_Init(_i2c, 0, address) == E_NO_ERROR) {
        mxc_i2c_slave_handler_t handler = slave_cb_i2c1;
        IRQn_Type irq = I2C1_IRQn;
        if (_i2c == MXC_I2C0) {
            handler = slave_cb_i2c0;
            irq = I2C0_IRQn;
        } else if (_i2c == MXC_I2C2) {
            handler = slave_cb_i2c2;
            irq = I2C2_IRQn;
        }
        NVIC_EnableIRQ(irq);
        MXC_I2C_SlaveTransactionAsync(_i2c, handler);
        _initialized = true;
    }
}

void TwoWire::end()
{
    if (!_initialized) {
        return;
    }
    MXC_I2C_Shutdown(_i2c);
    _initialized = false;
}

void TwoWire::setClock(uint32_t frequency)
{
    _clockFreq = frequency;
    if (_initialized && _isMaster) {
        MXC_I2C_SetFrequency(_i2c, _clockFreq);
    }
}

void TwoWire::beginTransmission(uint8_t address)
{
    _transmitting = true;
    _txAddress = address;
    _txBufferLength = 0;
}

uint8_t TwoWire::endTransmission(uint8_t sendStop)
{
    if (!_initialized) {
        begin();
    }

    mxc_i2c_req_t req;
    req.i2c = _i2c;
    req.addr = _txAddress;
    req.tx_buf = _txBuffer;
    req.tx_len = _txBufferLength;
    req.rx_buf = nullptr;
    req.rx_len = 0;
    req.restart = sendStop ? 0 : 1;
    req.callback = nullptr;

    int err = MXC_I2C_MasterTransaction(&req);

    _txBufferLength = 0;
    _transmitting = false;

    if (err == E_NO_ERROR) {
        return 0; /* success */
    }
    if (err == E_COMM_ERR) {
        return 2; /* NACK on address or data */
    }
    if (err == E_BAD_PARAM || err == E_OVERFLOW) {
        return 1; /* data too long / param */
    }
    return 4; /* other error */
}

uint8_t TwoWire::endTransmission(void)
{
    return endTransmission(1);
}

uint8_t TwoWire::requestFrom(uint8_t address, uint8_t quantity, uint32_t iaddress, uint8_t isize, uint8_t sendStop)
{
    if (!_initialized) {
        begin();
    }

    if (isize > 0) {
        beginTransmission(address);
        if (isize > 3) {
            isize = 3;
        }
        while (isize-- > 0) {
            write((uint8_t)((iaddress >> (isize * 8)) & 0xFFU));
        }
        endTransmission(false);
    }

    if (quantity > BUFFER_LENGTH) {
        quantity = BUFFER_LENGTH;
    }

    mxc_i2c_req_t req;
    req.i2c = _i2c;
    req.addr = address;
    req.tx_buf = nullptr;
    req.tx_len = 0;
    req.rx_buf = _rxBuffer;
    req.rx_len = quantity;
    req.restart = sendStop ? 0 : 1;
    req.callback = nullptr;

    _rxBufferIndex = 0;
    int err = MXC_I2C_MasterTransaction(&req);
    if (err == E_NO_ERROR) {
        _rxBufferLength = (uint16_t)req.rx_len;
    } else {
        _rxBufferLength = 0;
    }

    return (uint8_t)_rxBufferLength;
}

uint8_t TwoWire::requestFrom(uint8_t address, uint8_t quantity, uint8_t sendStop)
{
    return requestFrom(address, quantity, 0, 0, sendStop);
}

uint8_t TwoWire::requestFrom(uint8_t address, uint8_t quantity)
{
    return requestFrom(address, quantity, 0, 0, 1);
}

size_t TwoWire::write(uint8_t data)
{
    if (_txBufferLength >= BUFFER_LENGTH) {
        setWriteError();
        return 0;
    }
    _txBuffer[_txBufferLength++] = data;
    return 1;
}

size_t TwoWire::write(const uint8_t *data, size_t quantity)
{
    size_t written = 0;
    for (size_t i = 0; i < quantity; i++) {
        if (!write(data[i])) {
            break;
        }
        written++;
    }
    return written;
}

int TwoWire::available(void)
{
    return (int)(_rxBufferLength - _rxBufferIndex);
}

int TwoWire::read(void)
{
    if (_rxBufferIndex >= _rxBufferLength) {
        return -1;
    }
    return (int)_rxBuffer[_rxBufferIndex++];
}

int TwoWire::peek(void)
{
    if (_rxBufferIndex >= _rxBufferLength) {
        return -1;
    }
    return (int)_rxBuffer[_rxBufferIndex];
}

void TwoWire::flush(void)
{
    /* Master transactions are synchronous */
}

void TwoWire::onReceive(void (*function)(int))
{
    _onReceiveCallback = function;
}

void TwoWire::onRequest(void (*function)(void))
{
    _onRequestCallback = function;
}

void TwoWire::_slaveHandler(mxc_i2c_slave_event_t event, void *data)
{
    (void)data;
    switch (event) {
    case MXC_I2C_EVT_MASTER_WR:
        _rxBufferIndex = 0;
        _rxBufferLength = 0;
        break;

    case MXC_I2C_EVT_RX_THRESH:
        while (MXC_I2C_GetRXFIFOAvailable(_i2c) > 0 && _rxBufferLength < BUFFER_LENGTH) {
            unsigned char b = 0;
            MXC_I2C_ReadRXFIFO(_i2c, &b, 1);
            _rxBuffer[_rxBufferLength++] = b;
        }
        break;

    case MXC_I2C_EVT_MASTER_RD:
        _txBufferLength = 0;
        if (_onRequestCallback != nullptr) {
            _onRequestCallback();
        }
        if (_txBufferLength > 0) {
            MXC_I2C_WriteTXFIFO(_i2c, _txBuffer, _txBufferLength);
        }
        break;

    case MXC_I2C_EVT_TRANS_COMP:
        while (MXC_I2C_GetRXFIFOAvailable(_i2c) > 0 && _rxBufferLength < BUFFER_LENGTH) {
            unsigned char b = 0;
            MXC_I2C_ReadRXFIFO(_i2c, &b, 1);
            _rxBuffer[_rxBufferLength++] = b;
        }
        if (_rxBufferLength > 0 && _onReceiveCallback != nullptr) {
            _onReceiveCallback((int)_rxBufferLength);
        }
        break;

    default:
        break;
    }
}
