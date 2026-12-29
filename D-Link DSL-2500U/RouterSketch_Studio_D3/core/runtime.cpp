#include "Arduino.h"
#include "RouterSketch.h"
#include "gpio_channel.h"
#include "os.h"

VirtualSerial Serial;
static unsigned long boot;
static unsigned configured;
static bool latchProtocol;
static unsigned legacyHigh; // Keeps a successful level across OUTPUT on older firmware.
using Constructor = void (*)();
extern "C" Constructor __init_array_start[], __init_array_end[];

static unsigned long clockMs() {
    time_pair t;
    if (os_clock(1, &t) < 0) os_exit(2);
    return static_cast<unsigned long>(t.sec) * 1000UL + t.fraction / 1000000;
}
unsigned long millis() { return clockMs() - boot; }
void delay(unsigned long ms) {
    time_pair t = {static_cast<int>(ms / 1000), static_cast<int>((ms % 1000) * 1000000)};
    while (os_sleep(&t, &t) == -4) {}
}
void delayMicroseconds(unsigned us) {
    if (!us) return;
    if (us >= 1000) {
        time_pair time = {static_cast<int>(us / 1000000), static_cast<int>((us % 1000000) * 1000)};
        while (os_sleep(&time, &time) == -4) {}
        return;
    }
    time_pair t;
    if (os_clock(1, &t) < 0) os_exit(2);
    uint32_t start = static_cast<uint32_t>(t.sec) * 1000000u + t.fraction / 1000;
    do {
        if (os_clock(1, &t) < 0) os_exit(2);
    } while (static_cast<uint32_t>(t.sec) * 1000000u + t.fraction / 1000 - start < us);
}
int VirtualSerial::available() {
    int count = 0;
    return os_ioctl(0, 0x467f, &count) == 0 ? count : 0;
}
int VirtualSerial::read() {
    uint8_t c;
    return os_read(0, &c, 1) == 1 ? c : -1;
}
unsigned VirtualSerial::write(uint8_t c) { return write(&c, 1); }
unsigned VirtualSerial::write(const uint8_t *bytes, unsigned size) {
    unsigned sent = 0;
    while (sent < size) {
        int n = os_write(1, bytes + sent, size - sent);
        if (n == -4) continue;
        if (n <= 0) break;
        sent += n;
    }
    return sent;
}
void VirtualSerial::print(const char *s) {
    unsigned len = 0;
    while (s[len]) ++len;
    write(reinterpret_cast<const uint8_t *>(s), len);
}
void VirtualSerial::print(unsigned long v) {
    char digits[11];
    char *end = digits + sizeof(digits), *p = end;
    do { *--p = static_cast<char>('0' + v % 10); v /= 10; } while (v);
    write(reinterpret_cast<const uint8_t *>(p), end - p);
}
void VirtualSerial::print(long v) {
    if (v < 0) { print('-'); print(0UL - static_cast<unsigned long>(v)); }
    else print(static_cast<unsigned long>(v));
}
static int lamp(unsigned pin) {
    switch (pin) {
        case LED_INTERNET: return 0;
        case 2: case LED_DSL: return 1;
        case LED_STATUS: return 3;
        case 0: case LED_POWER: return 4;
        default: return -1;
    }
}
bool RouterSketchIO::transfer(const Request *requests, unsigned count, uint8_t *responses) {
    if (!count || count > maxRequests) return false;
    int bytes = static_cast<int>(count * sizeof(Request));
    int n;
    do { n = os_write(3, requests, bytes); } while (n == -4);
    if (n != bytes) return false;
    for (unsigned got = 0; got < count; got += n) {
        do { n = os_read(4, responses + got, count - got); } while (n == -4);
        if (n <= 0) return false;
    }
    return true;
}
static int reply(uint8_t op, uint8_t value) {
    RouterSketchIO::Request request = {op, value};
    uint8_t response;
    return RouterSketchIO::transfer(&request, 1, &response) ? response : -1;
}
static bool exchange(uint8_t op, uint8_t value) {
    return reply(op, value) == 'K';
}
bool setLed(unsigned pin, LedColor color) {
    int index = lamp(pin);
    return index >= 0 && exchange(static_cast<uint8_t>(index), static_cast<uint8_t>(color));
}
bool pinMode(unsigned pin, unsigned mode) {
    if (pin < NUM_DIGITAL_PINS && mode == OUTPUT) {
        if (latchProtocol) return exchange('O', pin);
        return pinMode(pin, OUTPUT, (legacyHigh >> pin) & 1u);
    }
    // Legacy named indicators use active-low levels and start off.
    return pinMode(pin, mode, HIGH);
}
bool pinMode(unsigned pin, unsigned mode, unsigned initial) {
    if (pin < NUM_DIGITAL_PINS) {
        if (mode == INPUT) {
            if (pin == D8 || !exchange('I', pin)) return false;
            legacyHigh &= ~(1u << pin);
            return true;
        }
        if (mode != OUTPUT || initial > HIGH || !exchange(initial ? 'H' : 'L', pin)) return false;
        if (!latchProtocol) legacyHigh = (legacyHigh & ~(1u << pin)) | (initial << pin);
        return true;
    }
    int i = lamp(pin);
    if (i < 0 || mode != OUTPUT || initial > HIGH) return false;
    configured |= 1U << i;
    return digitalWrite(pin, initial);
}
bool digitalWrite(unsigned pin, unsigned level) {
    if (level > HIGH) return false;
    if (pin < NUM_DIGITAL_PINS) {
        if (latchProtocol) return exchange(level ? '+' : '-', pin);
        if (!exchange(level ? 'h' : 'l', pin)) return false;
        legacyHigh = (legacyHigh & ~(1u << pin)) | (level << pin);
        return true;
    }
    int i = lamp(pin);
    return i >= 0 && (configured & (1U << i)) && setLed(pin, level == LOW ? LED_GREEN : LED_OFF);
}
int digitalRead(unsigned pin) {
    if (pin >= D8) return -1;
    int value = reply(latchProtocol ? 'G' : '?', pin);
    return value == '0' || value == '1' ? value - '0' : -1;
}
namespace RouterSketch {
bool uptime(unsigned long &seconds, unsigned *millisecond) {
    constexpr int clockBoottime = 7;
    time_pair t;
    if (os_clock(clockBoottime, &t) < 0) return false;
    seconds = static_cast<unsigned long>(t.sec);
    if (millisecond) *millisecond = static_cast<unsigned>(t.fraction) / 1000000;
    return true;
}
bool takeResetPress() { return reply('B', 0) == '1'; }
bool watchdogEnable(unsigned seconds) {
    return seconds >= 1 && seconds <= 120 && exchange('W', seconds);
}
bool watchdogFeed() { return exchange('F', 0); }
bool watchdogDisable() { return exchange('W', 0); }
Dht11Status readDht11(unsigned pin, Dht11Reading &reading) {
    if (pin >= D8) return Dht11Status::InvalidPin;
    int status = reply('D', pin);
    if (status >= 0 && status != 'P') legacyHigh &= ~(1u << pin);
    if (status < 0) return Dht11Status::IoError;
    if (status != 'K') return static_cast<Dht11Status>(status);
    uint8_t raw[5];
    unsigned got = 0;
    while (got < sizeof raw) {
        int n = os_read(4, raw + got, sizeof raw - got);
        if (n == -4) continue;
        if (n <= 0) return Dht11Status::IoError;
        got += n;
    }
    if (static_cast<uint8_t>(raw[0] + raw[1] + raw[2] + raw[3]) != raw[4])
        return Dht11Status::Checksum;
    unsigned fraction = raw[3] & 0x7f;
    unsigned humidity = raw[0] * 10u + raw[1];
    if (raw[1] > 9 || fraction > 9 || humidity > 1000) return Dht11Status::InvalidData;
    int temperature = raw[2] * 10 + static_cast<int>(fraction);
    reading.temperatureTenths = raw[3] & 0x80 ? -temperature : temperature;
    reading.humidityTenths = humidity;
    return Dht11Status::Ok;
}
}
extern "C" int main() {
    // The supervisor releases this gate only after validating the new process.
    if (!exchange('R', 1)) return 3;
    // Older supervisors explicitly reject unknown operations without touching a pin.
    latchProtocol = exchange('V', 1);
    boot = clockMs();
    for (auto ctor = __init_array_start; ctor != __init_array_end; ++ctor) (*ctor)();
    setup();
    for (;;) loop();
}
