#pragma once
#include <stddef.h>
#include <stdint.h>

class Print {
public:
    virtual size_t write(uint8_t byte) = 0;
    virtual size_t write(const uint8_t *bytes, size_t count) {
        size_t n = 0;
        while (n < count && write(bytes[n])) ++n;
        return n;
    }
    size_t print(const char *text) {
        size_t n = 0;
        while (text[n] && write(static_cast<uint8_t>(text[n]))) ++n;
        return n;
    }
    size_t print(char c) { return write(static_cast<uint8_t>(c)); }
    size_t print(unsigned long v, int base = 10) {
        if (base < 2 || base > 36) return 0;
        char digits[8 * sizeof(v) + 1], *p = digits + sizeof digits - 1;
        *p = '\0';
        do {
            unsigned d = v % static_cast<unsigned>(base);
            *--p = static_cast<char>(d < 10 ? '0' + d : 'A' + d - 10);
            v /= static_cast<unsigned>(base);
        } while (v);
        return print(p);
    }
    size_t print(long v, int base = 10) {
        if (base == 10 && v < 0) {
            size_t sign = write('-');
            return sign + print(0UL - static_cast<unsigned long>(v), base);
        }
        return print(static_cast<unsigned long>(v), base);
    }
    size_t print(unsigned v, int base = 10) { return print(static_cast<unsigned long>(v), base); }
    size_t print(int v, int base = 10) { return print(static_cast<long>(v), base); }
    size_t println() { return print("\r\n"); }
    template<typename T> size_t println(T value) {
        size_t n = print(value);
        return n + println();
    }
};
