// RouterSketch D3. Select software control of LAN on D8 without inversion.
// No pin writes until the first 0, 1 or b command in the sketch console.
#include <Arduino.h>
#include <RouterSketch.h>

constexpr unsigned lanPin = D8;
bool active, blink, lit;
unsigned long since;

void report() {
    Serial.print(!active ? "idle" : blink ? "blink" : lit ? "HIGH" : "LOW");
    auto link = RouterSketch::lanLink();
    Serial.println(link == RouterSketch::LinkState::Up ? " link=up" :
                   link == RouterSketch::LinkState::Down ? " link=down" : " link=?");
}

void applyLamp(bool on) {
    unsigned level = on ? HIGH : LOW;
    bool ok = active ? digitalWrite(lanPin, level) : pinMode(lanPin, OUTPUT, level);
    if (!ok) {
        active = blink = false;
        Serial.println("D8 unavailable");
        return;
    }
    active = true;
    lit = on;
    since = millis();
}

void setup() {
    Serial.begin(115200);
    Serial.println("LAN D8. 0 off, 1 on, b blink, ? state");
}

void loop() {
    int c = Serial.read();
    if (c == '?') report();
    if (c == '0' || c == '1' || c == 'b') {
        blink = c == 'b';
        applyLamp(c != '0');
        if (active) report();
    }
    if (blink && millis() - since >= 500) applyLamp(!lit);
    delay(10);
}
