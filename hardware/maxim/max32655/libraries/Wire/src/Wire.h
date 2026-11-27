/*
 * Copyright (c) 2026 MAX32655FTHR Arduino Core Contributors
 * Licensed under the Apache License, Version 2.0
 */

#ifndef TwoWire_h
#define TwoWire_h

#include <inttypes.h>
#include "Stream.h"
#include "i2c.h"

#define BUFFER_LENGTH 128
#define WIRE_HAS_END  1

class TwoWire : public Stream {
public:
    explicit TwoWire(mxc_i2c_regs_t *i2c);

    void begin();
    void begin(uint8_t address);
    void begin(int address) { begin((uint8_t)address); }
    void end();
    void setClock(uint32_t frequency);

    void beginTransmission(uint8_t address);
    void beginTransmission(int address) { beginTransmission((uint8_t)address); }
    uint8_t endTransmission(void);
    uint8_t endTransmission(uint8_t sendStop);

    uint8_t requestFrom(uint8_t address, uint8_t quantity);
    uint8_t requestFrom(uint8_t address, uint8_t quantity, uint8_t sendStop);
    uint8_t requestFrom(uint8_t address, uint8_t quantity, uint32_t iaddress, uint8_t isize, uint8_t sendStop);
    uint8_t requestFrom(int address, int quantity) { return requestFrom((uint8_t)address, (uint8_t)quantity, (uint8_t)1); }
    uint8_t requestFrom(int address, int quantity, int sendStop) { return requestFrom((uint8_t)address, (uint8_t)quantity, (uint8_t)sendStop); }

    virtual size_t write(uint8_t data) override;
    virtual size_t write(const uint8_t *data, size_t quantity) override;
    using Print::write;

    virtual int available(void) override;
    virtual int read(void) override;
    virtual int peek(void) override;
    virtual void flush(void) override;

    void onReceive(void (*function)(int));
    void onRequest(void (*function)(void));

    void _slaveHandler(mxc_i2c_slave_event_t event, void *data);

private:
    mxc_i2c_regs_t *_i2c;
    bool _initialized;
    bool _isMaster;
    uint32_t _clockFreq;

    uint8_t _txAddress;
    uint8_t _txBuffer[BUFFER_LENGTH];
    uint16_t _txBufferLength;
    bool _transmitting;

    uint8_t _rxBuffer[BUFFER_LENGTH];
    uint16_t _rxBufferIndex;
    uint16_t _rxBufferLength;

    void (*_onReceiveCallback)(int);
    void (*_onRequestCallback)(void);
};

extern TwoWire Wire;
extern TwoWire Wire1;
extern TwoWire Wire2;

#endif
