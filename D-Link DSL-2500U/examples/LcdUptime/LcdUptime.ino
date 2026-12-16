#include <Arduino.h>
#include <Wire.h>
#include <RouterSketch.h>
#include "Lcd1602.h"

constexpr unsigned sdaPin = 2;  // DSL
constexpr unsigned sclPin = 3;  // Internet
constexpr unsigned framesPerSecond = 2;
Lcd1602 lcd(0x27);

char screen[2][17] = {"Uptime         d", "00:00:00  =^.^=)"};
const char tail[] = {')', '|', '(', '|'};
bool connected, haveFrame;
unsigned long lastFrame, shownSeconds, frames, missedFrames, missedSeconds, drawMs;

void twoDigits(char *out, unsigned value) {
    out[0] = '0' + value / 10;
    out[1] = '0' + value % 10;
}

void makeScreen(unsigned long seconds, unsigned long frame) {
    unsigned long days = seconds / 86400;
    for (int i = 14; i >= 10; --i) {
        screen[0][i] = (days || i == 14) ? '0' + days % 10 : ' ';
        days /= 10;
    }
    twoDigits(screen[1], seconds / 3600 % 24);
    twoDigits(screen[1] + 3, seconds / 60 % 60);
    twoDigits(screen[1] + 6, seconds % 60);
    screen[1][15] = tail[frame % sizeof tail];
}

void console() {
    static char command[7];
    static unsigned used;
    while (Serial.available()) {
        int c = Serial.read();
        if (c < 0) break;
        if (c == '\r') continue;
        if (c != '\n') {
            if (used < sizeof command) command[used++] = static_cast<char>(c);
            continue;
        }
        bool status = used == 6;
        for (unsigned i = 0; status && i < used; ++i) status = command[i] == "status"[i];
        used = 0;
        if (!status) { Serial.println("Command: status"); continue; }
        Serial.print("LCD online="); Serial.print(connected ? 1 : 0);
        Serial.print(" shown_s="); Serial.print(shownSeconds);
        Serial.print(" frames="); Serial.print(frames);
        Serial.print(" missed_frames="); Serial.print(missedFrames);
        Serial.print(" missed_s="); Serial.print(missedSeconds);
        Serial.print(" draw_ms="); Serial.print(drawMs);
        Serial.print(" i2c_errors="); Serial.println(Wire.errorCount());
    }
}

void setup() {
    Serial.begin(115200);
    Wire.setPins(sdaPin, sclPin);
}

void loop() {
    console();
    if (!connected) {
        if (!lcd.begin()) { delay(1000); return; }
        connected = true;
        haveFrame = false;
    }
    unsigned long seconds;
    unsigned millisecond;
    if (!RouterSketch::uptime(seconds, &millisecond)) { delay(100); return; }
    unsigned long frame = seconds * framesPerSecond + millisecond * framesPerSecond / 1000;
    if (haveFrame && frame == lastFrame) { delay(15); return; }
    makeScreen(seconds, frame);
    unsigned long start = millis();
    if (!lcd.show(screen)) { connected = false; delay(1000); return; }
    drawMs = millis() - start;
    if (haveFrame) {
        missedFrames += frame - lastFrame - 1;
        if (seconds - shownSeconds > 1) missedSeconds += seconds - shownSeconds - 1;
    } else {
        Serial.println("LCD ready");
    }
    shownSeconds = seconds;
    lastFrame = frame;
    haveFrame = true;
    ++frames;
}
