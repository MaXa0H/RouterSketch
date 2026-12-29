#include <Arduino.h>
#include <RouterSketch.h>

// Defaults: logical 2 is the green DSL LED. RESET clicks are queued by the OS.
constexpr unsigned lightPin = 2;
unsigned long presses;
bool lightOn;

void setup() {
    Serial.begin();
    if (!pinMode(lightPin, OUTPUT, HIGH)) Serial.println("pin unavailable");
    RouterSketch::watchdogEnable(5);
    Serial.println("Ready. Press RESET briefly or send ? for the count.");
}

void loop() {
    if (RouterSketch::takeResetPress()) {
        ++presses;
        lightOn = !lightOn;
        if (!digitalWrite(lightPin, lightOn ? LOW : HIGH)) Serial.println("write failed");
        Serial.print("presses=");
        Serial.println(presses);
    }
    if (Serial.available() && Serial.read() == '?') {
        Serial.print("presses=");
        Serial.println(presses);
    }
    RouterSketch::watchdogFeed();
    delay(20);
}
