#pragma once
#include <Arduino.h>
#include <Wire.h>

// PCF8574 backpack: RS=P0, RW=P1, E=P2, backlight=P3, D4..D7=P4..P7.
class Lcd1602 {
public:
    explicit Lcd1602(uint8_t address) : address(address) {}

    bool begin() {
        queued = 0;
        if (!Wire.begin()) return false;
        Wire.beginTransmission(address);
        Wire.write(backlight);  // Start with E low, even after a sketch restart.
        dataMode = false;
        if (Wire.endTransmissionNoStretch()) return false;
        delay(50);
        // Synchronize even if the previous sketch stopped between two nibbles.
        for (int i = 0; i < 4; ++i) {
            Wire.beginTransmission(address);
            uint8_t port = (i == 3 ? 0x20 : 0x30) | backlight;
            Wire.write(port);
            pulse(port);
            if (Wire.endTransmissionNoStretch()) return false;
            delay(i == 0 ? 5 : 1);
        }
        if (!send(0x28) || !send(0x08) || !send(0x01) || !flush()) return false;
        delay(3);  // Clear display takes longer than ordinary commands.
        if (!send(0x06) || !send(0x0c) || !flush()) return false;
        for (auto &row : shown)
            for (char &cell : row) cell = ' ';
        return true;
    }

    bool show(const char (&rows)[2][17]) {
        for (unsigned row = 0; row < 2; ++row) {
            bool sequential = false;
            for (unsigned col = 0; col < 16; ++col) {
                if (rows[row][col] == shown[row][col]) {
                    sequential = false;
                    continue;
                }
                if (!sequential && !send(0x80 + row * 0x40 + col)) return false;
                if (!send(rows[row][col], true)) return false;
                sequential = true;
            }
        }
        if (!flush()) return false;
        for (unsigned row = 0; row < 2; ++row)
            for (unsigned col = 0; col < 16; ++col) shown[row][col] = rows[row][col];
        return true;
    }

private:
    static constexpr uint8_t backlight = 0x08, enable = 0x04;
    const uint8_t address;
    unsigned queued = 0;  // PCF8574 bytes already in the Wire buffer
    bool dataMode = false;
    char shown[2][16];

    void pulse(uint8_t port) {
        Wire.write(port | enable);
        Wire.write(port);
    }
    bool flush() {
        if (!queued) return true;
        queued = 0;
        return Wire.endTransmissionNoStretch() == 0;
    }
    bool send(uint8_t value, bool data = false) {
        // The LCD latches D4..D7 on the falling edge of E. Set RS separately
        // before its rising edge whenever switching between commands and text.
        unsigned needed = data == dataMode ? 4 : 5;
        if (queued + needed > 32 && !flush()) return false;
        if (!queued) Wire.beginTransmission(address);
        uint8_t flags = backlight | (data ? 1 : 0);
        uint8_t upper = (value & 0xf0) | flags;
        if (data != dataMode) Wire.write(upper);
        pulse(upper);
        pulse(static_cast<uint8_t>(value << 4) | flags);
        queued += needed;
        dataMode = data;
        return true;
    }
};
