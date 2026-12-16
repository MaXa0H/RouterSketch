// RouterSketch 1.5.0+. Assign USB (U, lower R1 beside X1) to the pin below.
// Only use with a free output. Serial commands: 0, 1, b (1 Hz), ?.
#include <Arduino.h>

constexpr unsigned outputPin = 7;
bool running, blinking;
unsigned level = HIGH;
unsigned long changed;

void report() {
    if (!running) Serial.println("Output unavailable");
    else if (blinking) Serial.println("Blink 1 Hz");
    else Serial.println(level == HIGH ? "Command HIGH" : "Command LOW");
}

void setLevel(unsigned next) {
    if (!digitalWrite(outputPin, next)) {
        running = blinking = false;
        report();
        return;
    }
    level = next;
    changed = millis();
}

void setup() {
    Serial.begin(115200);
    running = pinMode(outputPin, OUTPUT, HIGH);
    changed = millis();
    report();
}

void loop() {
    int c = Serial.read();
    if (c == '?') report();
    if (running && (c == '0' || c == '1' || c == 'b')) {
        blinking = c == 'b';
        setLevel(c == '0' ? LOW : HIGH);
        if (running) report();
    }
    if (running && blinking && millis() - changed >= 500)
        setLevel(level == LOW ? HIGH : LOW);
    delay(5);
}
