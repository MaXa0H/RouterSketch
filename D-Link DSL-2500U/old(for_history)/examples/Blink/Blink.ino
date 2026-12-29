#include <Arduino.h>
bool on;
unsigned long edge;
char line[12];
unsigned used;
void setup() {
    Serial.begin(115200);
    pinMode(LED_POWER, OUTPUT);
    digitalWrite(LED_POWER, LOW);
    on = true;
    edge = millis();
    Serial.println("Blink ready");
}
void loop() {
    if (millis() - edge >= 1000) {
        on = !on;
        digitalWrite(LED_POWER, on ? LOW : HIGH);
        edge = millis();
    }
    while (Serial.available()) {
        int c = Serial.read();
        if (c == '\n') {
            line[used] = 0;
            const char *q = "uptime";
            unsigned i = 0;
            while (line[i] && line[i] == q[i]) ++i;
            if (!line[i] && !q[i]) { Serial.print("uptime_ms="); Serial.println(millis()); }
            else Serial.println("Commands: uptime");
            used = 0;
        } else if (c >= 32 && used < sizeof(line) - 1) line[used++] = (char)c;
    }
    delay(10);
}
