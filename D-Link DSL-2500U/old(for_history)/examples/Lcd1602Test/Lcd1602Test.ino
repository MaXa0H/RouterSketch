#include <Arduino.h>
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

constexpr unsigned sdaPin = 2;  // DSL
constexpr unsigned sclPin = 3;  // Internet
constexpr uint8_t lcdAddress = 0x27;
LiquidCrystal_I2C lcd(lcdAddress, 16, 2);

void setup() {
    Serial.begin(115200);
    if (!Wire.setPins(sdaPin, sclPin) || !Wire.begin()) {
        Serial.println("I2C bus unavailable; check SDA, SCL and pull-ups");
        return;
    }
    Wire.beginTransmission(lcdAddress);
    if (Wire.endTransmission() != 0) {
        Serial.println("LCD address 0x27 did not acknowledge");
        return;
    }
    Serial.println("LCD address 0x27 acknowledged");
    unsigned long before = Wire.errorCount();
    lcd.init();
    lcd.backlight();
    lcd.setCursor(0, 0);
    lcd.print("RouterSketch");
    lcd.setCursor(0, 1);
    lcd.print("I2C 0x27 OK");
    if (Wire.errorCount() != before) {
        Serial.println("LCD write error");
        return;
    }
    Serial.println("LCD text sent");
    if (Wire.requestFrom(lcdAddress, 1) == 1) {
        Serial.print("Expander port readback: ");
        Serial.println(Wire.read());
    }
}

void loop() { delay(1000); }
