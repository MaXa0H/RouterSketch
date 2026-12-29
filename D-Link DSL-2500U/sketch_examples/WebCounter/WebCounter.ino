#include <Arduino.h>

// Секундомер в ОЗУ. GPIO свободны, работа продолжается при закрытом браузере.
bool paused;
unsigned long seconds, remainderMs, previousMs, publishedMs;

void updateTimer() {
    unsigned long now = millis();
    unsigned long elapsed = now - previousMs;
    previousMs = now;
    if (paused) return;
    remainderMs += elapsed;
    seconds += remainderMs / 1000;
    remainderMs %= 1000;
}

void printValue() {
    Serial.print("{\"seconds\":");
    Serial.print(seconds);
    Serial.print(",\"paused\":");
    Serial.print(paused ? "true" : "false");
    Serial.println("}");
}

void publish() {
    Serial.print("WC1 ");
    printValue();
    publishedMs = millis();
}

bool validId(const char *id) {
    for (unsigned i = 0; i < 8; ++i) {
        char c = id[i];
        if (!(c >= '0' && c <= '9') && !(c >= 'a' && c <= 'f')) return false;
    }
    return id[8] == 0;
}

bool matches(const char *line, const char *prefix) {
    while (*prefix) {
        if (*line++ != *prefix++) return false;
    }
    return true;
}

void command(const char *line) {
    if (matches(line, "status") && !line[6]) {
        publish();
        return;
    }
    // Задаём состояние явно. Повтор команды оставляет тот же режим.
    bool pause = matches(line, "wc pause ");
    bool run = matches(line, "wc run ");
    if (!pause && !run) {
        Serial.println("Commands: status, wc pause 1234abcd, wc run 1234abcd");
        return;
    }
    const char *id = line + (pause ? 9 : 7);
    if (!validId(id)) {
        Serial.println("ERR id");
        return;
    }
    updateTimer();
    paused = pause;
    Serial.print("WCACK ");
    Serial.print(id);
    Serial.print(' ');
    printValue();
    publish();
}

void readCommands() {
    static char line[24];
    static unsigned used;
    static bool invalid;
    // Длинную строку отклоняем целиком. Хвост не должен стать второй командой.
    for (unsigned i = 0; i < 64 && Serial.available() > 0; ++i) {
        int c = Serial.read();
        if (c < 0) return;
        if (c == '\n') {
            line[used] = 0;
            if (invalid) Serial.println("ERR input");
            else if (used) command(line);
            used = 0;
            invalid = false;
        } else if (c == '\r') {
            continue;
        } else if (c < 32 || c > 126 || used == sizeof(line) - 1) {
            invalid = true;
        } else {
            line[used++] = static_cast<char>(c);
        }
    }
}

void setup() {
    Serial.begin(115200);
    previousMs = millis();
    publish();
}

void loop() {
    updateTimer();
    readCommands();
    if (millis() - publishedMs >= 1000) publish();
    delay(20);
}
