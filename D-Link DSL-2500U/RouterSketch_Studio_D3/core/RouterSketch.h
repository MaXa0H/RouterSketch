#pragma once
#include <stdint.h>

namespace RouterSketch {
enum class LinkState : uint8_t { Unknown, Down, Up };

// Physical Ethernet carrier. Logical LAN port numbers start at 1.
// Unknown means this port or its status is unavailable.
LinkState lanLink(unsigned port = 1);
// Time since the router booted. The optional fraction is 0..999 milliseconds.
bool uptime(unsigned long &seconds, unsigned *millisecond = nullptr);
bool takeResetPress(); // consumes one debounced short release
bool watchdogEnable(unsigned seconds); // 1..120; feed at a healthy checkpoint
bool watchdogFeed();
bool watchdogDisable();

enum class Dht11Status : uint8_t {
    Ok='K', Unsupported='E', InvalidPin='P', TooSoon='A', LineLow='L',
    NoResponse='N', Timing='T', Checksum='C', IoError='X', InvalidData='V'
};
struct Dht11Reading {
    int16_t temperatureTenths;       // 237 means 23.7 degrees Celsius
    uint16_t humidityTenths;         // 543 means 54.3 percent relative humidity
};
// The pin is a logical number. An error leaves reading unchanged.
Dht11Status readDht11(unsigned pin, Dht11Reading &reading);
}
