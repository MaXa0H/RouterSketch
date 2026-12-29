// Проверка ACK одного известного адреса. Данные в регистры не пишем.
// SDA = 2, SCL = 3. На стороне платы обе подтяжки только к 3,3 В.
#include <Arduino.h>
#include <Wire.h>

constexpr uint8_t address = 0x27;

void probe() {
    if (!Wire.begin()) {
        Serial.println("Bus unavailable. Check SDA, SCL and pull-ups");
        return;
    }
    Wire.beginTransmission(address);
    const uint8_t result = Wire.endTransmission();
    Wire.end();
    if (result == 0) Serial.println("ACK");
    else {
        Serial.print("I2C error=");
        Serial.println(result);
    }
}

void setup() {
    Serial.begin();
    Serial.println("I2cCheck ready. ? probe");
    if (!Wire.setPins(2, 3)) Serial.println("Pin error");
}

void loop() {
    if (Serial.read() == '?') probe();
    delay(20);
}
