// Логический 7 → USB, нижняя площадка R1, только выход. Проверьте назначение и отсоедините нагрузку.
// Выход не включается до первой команды 0, 1 или b.
#include <Arduino.h>

constexpr unsigned outputPin = 7;
constexpr unsigned long halfPeriodMs = 500;
bool active, blinking;
unsigned level;
unsigned long since;

void report() {
    if (!active) Serial.println("idle");
    else if (blinking) Serial.println("blink");
    else Serial.println(level == HIGH ? "HIGH" : "LOW");
}

void applyLevel(unsigned next) {
    const bool ok = active ? digitalWrite(outputPin, next)
                           : pinMode(outputPin, OUTPUT, next);
    if (!ok) {
        active = blinking = false;
        Serial.println("Output unavailable");
        return;
    }
    active = true;
    level = next;
    since = millis();
}

void setup() {
    Serial.begin();
    Serial.println("UsbOut ready. 0 LOW, 1 HIGH, b blink, ? status");
}

void loop() {
    const int c = Serial.read();
    if (c == '?') report();
    if (c == '0' || c == '1' || c == 'b') {
        blinking = (c == 'b');
        applyLevel(c == '0' ? LOW : HIGH);
        if (active) report();
    }
    if (blinking && millis() - since >= halfPeriodMs)
        applyLevel(level == LOW ? HIGH : LOW);
    delay(10);
}
