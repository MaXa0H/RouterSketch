#pragma once
#include <stdint.h>
#include "binary.h"
constexpr unsigned LOW = 0, HIGH = 1, INPUT = 0, OUTPUT = 1;
constexpr unsigned INPUT_PULLUP = 2;  // Unsupported on this board, pinMode returns false.
// D0..D7 retain their existing assignments. D8 can only drive the LAN LED.
constexpr unsigned D8 = 8;
constexpr unsigned NUM_DIGITAL_PINS = D8 + 1;
// Named lamp commands keep their original ABI, independently of the pin map.
constexpr unsigned LED_POWER = 0x80, LED_BUILTIN = LED_POWER, LED_DSL = 0x82;
constexpr unsigned LED_INTERNET = 0x81, LED_STATUS = 0x84;
enum LedColor { LED_OFF, LED_GREEN, LED_RED };
bool setLed(unsigned pin, LedColor color);
bool pinMode(unsigned pin, unsigned mode);
bool pinMode(unsigned pin, unsigned mode, unsigned initial);
bool digitalWrite(unsigned pin, unsigned level);
int digitalRead(unsigned pin); // LOW, HIGH, or -1 on error
unsigned long millis();
void delay(unsigned long ms);
void delayMicroseconds(unsigned us);
void setup();
void loop();

class VirtualSerial {
public:
    void begin(unsigned long = 115200) {}
    explicit operator bool() const { return true; }
    int available();
    int read();
    unsigned write(uint8_t byte);
    unsigned write(const uint8_t *bytes, unsigned size);
    void print(const char *text);
    void print(char value) { write(static_cast<uint8_t>(value)); }
    void print(unsigned long value);
    void print(long value);
    void print(unsigned value) { print(static_cast<unsigned long>(value)); }
    void print(int value) { print(static_cast<long>(value)); }
    void println() { print("\r\n"); }
    template<typename T> void println(T value) { print(value); println(); }
};
extern VirtualSerial Serial;
