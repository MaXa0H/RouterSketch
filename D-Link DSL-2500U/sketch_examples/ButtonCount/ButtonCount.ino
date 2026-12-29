// Логический 4 → свободный GPIO4. Внешняя подтяжка 10 кОм к 3,3 В.
// От входа через резистор 1 кОм и нормально разомкнутую кнопку к GND.
#include <Arduino.h>

constexpr unsigned button = 4;
constexpr unsigned long debounceMs = 35;
int sample = -1;
int stable = -1;
unsigned long since, presses;
bool ready;

void report() {
    Serial.print("presses=");
    Serial.println(presses);
}

void setup() {
    Serial.begin();
    ready = pinMode(button, INPUT);
    Serial.println(ready ? "ButtonCount ready. ? count" : "Input unavailable");
}

void loop() {
    if (!ready) { delay(100); return; }
    const int level = digitalRead(button);
    if (level < 0) {
        Serial.println("Read failed");
        ready = false;
        return;
    }
    const unsigned long now = millis();
    if (level != sample) {
        sample = level;
        since = now;
    } else if (sample != stable && now - since >= debounceMs) {
        // Не засчитываем уже зажатую при запуске кнопку.
        if (stable == HIGH && sample == LOW) {
            ++presses;
            report();
        }
        stable = sample;
    }
    if (Serial.read() == '?') report();
    delay(5);
}
