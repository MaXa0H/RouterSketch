#include "Arduino.h"
#include "Wire.h"
#include "gpio_channel.h"

TwoWire Wire;

bool TwoWire::setPins(unsigned data, unsigned clock) {
    if (ready || data >= D8 || clock >= D8 || data == clock) return false;
    sda = data;
    scl = clock;
    return true;
}

bool TwoWire::level(unsigned pin, bool released) {
    bool ok = released ? pinMode(pin, INPUT) : pinMode(pin, OUTPUT, LOW);
    if (!ok) result = BusError;
    return ok;
}

void TwoWire::releaseLines() {
    pinMode(scl, INPUT);
    pinMode(sda, INPUT);
    held = false;
}

bool TwoWire::begin() {
    end();
    result = Ok;
    if (level(sda, true) && raiseClock()) {
        int data = digitalRead(sda);
        if (data == LOW) {
            // A sketch can be stopped in the middle of ACK or a peripheral read.
            // Clock the single-master bus clear with SDA released, then issue STOP.
            for (unsigned pulse = 0; pulse < 9 && data == LOW; ++pulse) {
                if (!level(scl, false)) break;
                delayMicroseconds(5);
                if (!raiseClock()) break;
                data = digitalRead(sda);
            }
            if (data == HIGH && level(scl, false) && level(sda, false) && raiseClock() && level(sda, true)) {
                delayMicroseconds(5);
                data = digitalRead(sda);
            }
        }
        ready = data == HIGH && result == Ok;
    }
    if (!ready) {
        if (result == Ok) result = BusError;
        releaseLines();
        ++failures;
    }
    return ready;
}

void TwoWire::end() {
    if (held) finish(true);
    if (ready) releaseLines();
    ready = transmitting = false;
    received = consumed = count = 0;
}

bool TwoWire::raiseClock() {
    if (!level(scl, true)) return false;
    unsigned long since = millis();
    for (;;) {
        int state = digitalRead(scl);
        if (state == HIGH) { delayMicroseconds(5); return true; }
        if (state < 0) { result = BusError; return false; }
        if (millis() - since >= 25) { result = Timeout; return false; }
    }
}

bool TwoWire::start() {
    if (!ready) { result = BusError; return false; }
    if (!level(sda, true) || !raiseClock()) return false;
    if (digitalRead(sda) != HIGH) { result = BusError; return false; }
    if (!level(sda, false)) return false;
    delayMicroseconds(5);
    held = true;
    return level(scl, false);
}

void TwoWire::finish(bool sendStop) {
    if (!ready) return;
    if (result == BusError || result == Timeout || !held) {
        releaseLines();
        return;
    }
    if (!sendStop && result == Ok) return;
    if (level(sda, false) && raiseClock()) {
        level(sda, true);
        delayMicroseconds(5);
        if (digitalRead(sda) != HIGH) result = BusError;
    }
    releaseLines();
}

bool TwoWire::putByte(uint8_t value, uint8_t nack) {
    for (unsigned mask = 0x80; mask; mask >>= 1) {
        bool one = (value & mask) != 0;
        if (!level(sda, one) || !raiseClock()) return false;
        if (one && digitalRead(sda) != HIGH) { result = BusError; return false; }
        if (!level(scl, false)) return false;
    }
    if (!level(sda, true) || !raiseClock()) return false;
    int ack = digitalRead(sda);
    if (!level(scl, false)) return false;
    if (ack != LOW) result = ack == HIGH ? nack : static_cast<uint8_t>(BusError);
    return result == Ok;
}

bool TwoWire::getByte(uint8_t &value, bool acknowledge) {
    value = 0;
    if (!level(sda, true)) return false;
    for (unsigned i = 0; i < 8; ++i) {
        if (!raiseClock()) return false;
        int bit = digitalRead(sda);
        if (bit < 0) { result = BusError; return false; }
        value = static_cast<uint8_t>((value << 1) | bit);
        if (!level(scl, false)) return false;
    }
    return level(sda, !acknowledge) && raiseClock() && level(scl, false) && level(sda, true);
}

bool TwoWire::putByteNoStretch(uint8_t value, uint8_t nack) {
    // On the BCM6338 each queued operation goes through the supervisor and
    // sysfs. Even two consecutive GPIO changes exceed the 100 kHz setup time.
    // SCL starts and ends low. SDA is always released for the ninth clock.
    RouterSketchIO::Request requests[RouterSketchIO::maxRequests];
    uint8_t expected[RouterSketchIO::maxRequests], replies[RouterSketchIO::maxRequests];
    unsigned count = 0;
    auto add = [&](uint8_t op, unsigned pin, uint8_t response) {
        requests[count] = {op, static_cast<uint8_t>(pin)};
        expected[count++] = response;
    };
    bool previous = false;
    for (unsigned mask = 0x80; mask; mask >>= 1) {
        bool one = (value & mask) != 0;
        if (mask == 0x80 || one != previous) add(one ? 'I' : 'L', sda, 'K');
        previous = one;
        add('I', scl, 'K');
        add('L', scl, 'K');
    }
    if (!previous) add('I', sda, 'K');
    add('I', scl, 'K');
    add('?', scl, '1');
    unsigned ack = count;
    add('?', sda, '0');
    add('L', scl, 'K');
    if (!RouterSketchIO::transfer(requests, count, replies)) { result = BusError; return false; }
    for (unsigned i = 0; i < count; ++i) {
        if (replies[i] == expected[i]) continue;
        if (i == ack && replies[i] == '1') result = nack;
        else { result = BusError; return false; }
    }
    return result == Ok;
}

void TwoWire::beginTransmission(uint8_t target) {
    received = consumed = count = 0;
    address = target;
    result = ready && target < 128 ? Ok : BusError;
    transmitting = true;
}

size_t TwoWire::write(uint8_t value) {
    if (!transmitting || result != Ok) return 0;
    if (count == sizeof buffer) { result = Overflow; return 0; }
    buffer[count++] = value;
    return 1;
}

size_t TwoWire::write(const uint8_t *data, size_t length) {
    size_t n = 0;
    while (n < length && write(data[n])) ++n;
    return n;
}

uint8_t TwoWire::endTransmission(bool sendStop) {
    return transmit(sendStop, false);
}

uint8_t TwoWire::endTransmissionNoStretch(bool sendStop) {
    return transmit(sendStop, true);
}

uint8_t TwoWire::transmit(bool sendStop, bool noStretch) {
    if (!transmitting) result = BusError;
    transmitting = false;
    auto put = noStretch ? &TwoWire::putByteNoStretch : &TwoWire::putByte;
    if (result == Ok && start() && (this->*put)(address << 1, AddressNack)) {
        for (unsigned i = 0; i < count; ++i)
            if (!(this->*put)(buffer[i], DataNack)) break;
    }
    finish(sendStop);
    if (result != Ok) ++failures;
    return result;
}

size_t TwoWire::requestFrom(uint8_t target, size_t length, bool sendStop) {
    consumed = received = 0;
    transmitting = false;
    result = ready && target < 128 ? Ok : BusError;
    if (length > sizeof buffer) result = Overflow;
    if (result == Ok && length && start() && putByte((target << 1) | 1, AddressNack)) {
        while (received < length && getByte(buffer[received], received + 1U < length)) ++received;
    }
    finish(sendStop || !length);
    if (result != Ok) { received = 0; ++failures; }
    return received;
}

int TwoWire::read() { return available() ? buffer[consumed++] : -1; }
