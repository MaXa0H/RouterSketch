#include <Arduino.h>
#include <RouterSketch.h>

RouterSketch::LinkState lastLink;
unsigned long lastPoll;

void printLink(RouterSketch::LinkState state) {
    switch (state) {
        case RouterSketch::LinkState::Up:   Serial.println("lan=up"); break;
        case RouterSketch::LinkState::Down: Serial.println("lan=down"); break;
        default:                            Serial.println("lan=unknown"); break;
    }
}

void setup() {
    Serial.begin(115200);
    lastLink = RouterSketch::lanLink();
    lastPoll = millis();
    Serial.print("event ");
    printLink(lastLink);
}

void loop() {
    unsigned long now = millis();
    if (now - lastPoll >= 250) {
        lastPoll = now;
        RouterSketch::LinkState current = RouterSketch::lanLink();
        if (current != lastLink) {
            lastLink = current;
            Serial.print("event ");
            printLink(current);
        }
    }
    while (Serial.available() > 0) {
        if (Serial.read() == '?') printLink(RouterSketch::lanLink());
    }
    delay(20);
}
