// Factory sketch. No calls to the pin, lamp or bus APIs.
#include <Arduino.h>
void setup() {
    Serial.begin();
    Serial.println("Idle ready");
}

void loop() {
    static char line[8];
    static unsigned used;
    while (Serial.available()) {
        int c = Serial.read();
        if (c < 0) break;
        if (c == '\n') {
            const char *q = "uptime";
            unsigned i = 0;
            while (i < used && q[i] && q[i] == line[i]) ++i;
            if (i == used && !q[i]) {
                Serial.print("uptime_ms=");
                Serial.println(millis());
            } else Serial.println("Commands: uptime");
            used = 0;
        } else if (c != '\r' && used < sizeof line) line[used++] = char(c);
    }
    delay(20);
}
