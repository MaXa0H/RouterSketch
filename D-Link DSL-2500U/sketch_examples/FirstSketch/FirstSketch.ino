// Счётчик в ОЗУ. Для работы нужен только «Виртуальный Serial».
#include <Arduino.h>

constexpr unsigned long periodMs = 1000;
unsigned long lastTick;
unsigned long ticks;
bool paused;

void report() {
    Serial.print("ticks=");
    Serial.print(ticks);
    Serial.println(paused ? " paused" : " running");
}

void setup() {
    Serial.begin();
    Serial.println("FirstSketch ready. ? status, p pause, r run, z zero");
    lastTick = millis();
}

void loop() {
    const unsigned long now = millis();
    if (!paused && now - lastTick >= periodMs) {
        const unsigned long steps = (now - lastTick) / periodMs;
        ticks += steps;
        lastTick += steps * periodMs;
        report();
    }

    const int c = Serial.read();
    if (c == 'p') paused = true;
    if (c == 'r' && paused) {
        paused = false;
        lastTick = now;
    }
    if (c == 'z') {
        ticks = 0;
        lastTick = now;
    }
    if (c == '?' || c == 'p' || c == 'r' || c == 'z') report();
    delay(10);
}
