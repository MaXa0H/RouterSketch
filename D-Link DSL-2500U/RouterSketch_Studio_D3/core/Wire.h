#pragma once
#include <stddef.h>
#include <stdint.h>

// Software I2C controller. Both logical pins must be non-inverted and have
// external pull-ups. The 1.3.0 supervisor implements low and release.
class TwoWire {
public:
    bool setPins(unsigned sda, unsigned scl);
    bool begin();
    void end();
    void beginTransmission(uint8_t address);
    size_t write(uint8_t value);
    size_t write(const uint8_t *data, size_t count);
    uint8_t endTransmission(bool sendStop = true);
    // Single master, addressed device cannot stretch SCL (e.g. PCF8574).
    // Batch the GPIO edges of one byte; check ACK before sending the next byte.
    uint8_t endTransmissionNoStretch(bool sendStop = true);
    size_t requestFrom(uint8_t address, size_t count, bool sendStop = true);
    int available() const { return received - consumed; }
    int read();
    int peek() const { return available() ? buffer[consumed] : -1; }
    uint8_t lastError() const { return result; }
    unsigned long errorCount() const { return failures; }
private:
    enum : uint8_t { Ok, Overflow, AddressNack, DataNack, BusError, Timeout };
    bool level(unsigned pin, bool released);
    bool raiseClock();
    bool start();
    void finish(bool sendStop);
    bool putByte(uint8_t value, uint8_t nack);
    bool putByteNoStretch(uint8_t value, uint8_t nack);
    uint8_t transmit(bool sendStop, bool noStretch);
    bool getByte(uint8_t &value, bool acknowledge);
    void releaseLines();
    unsigned sda = 2, scl = 3;
    bool ready = false, held = false, transmitting = false;
    uint8_t address = 0, count = 0, consumed = 0, received = 0, result = Ok;
    uint8_t buffer[32] = {};
    unsigned long failures = 0;
};

extern TwoWire Wire;
