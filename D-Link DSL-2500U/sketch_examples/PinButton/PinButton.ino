// Выберите «Передать нажатие в скетч». Нажмите и сразу отпустите RESET.
// Работает после загрузки Linux. Длительное удержание удаляет настройки!
#include <Arduino.h>
#include <RouterSketch.h>

unsigned long presses;

void report() {
    Serial.print("presses=");
    Serial.println(presses);
}

void setup() {
    Serial.begin();
    Serial.println("Short RESET click or ? for count");
    if (!RouterSketch::watchdogEnable(5)) Serial.println("Watchdog unavailable");
}

void loop() {
    if (RouterSketch::takeResetPress()) {
        ++presses;
        report();
    }
    if (Serial.read() == '?') report();
    RouterSketch::watchdogFeed();
    delay(20);
}
