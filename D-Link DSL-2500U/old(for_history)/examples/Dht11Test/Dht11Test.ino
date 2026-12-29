#include <Arduino.h>
#include <RouterSketch.h>

using RouterSketch::Dht11Reading;
using RouterSketch::Dht11Status;

constexpr unsigned dataPin = 2;  // In the default map this is GPIO2, the former DSL LED.
constexpr unsigned long intervalMs = 3000;
Dht11Reading lastGood;
bool haveReading;
unsigned long ageSeconds, ageTickMs;

const char *stateName(RouterSketch::Dht11Status status) {
    switch (status) {
    case Dht11Status::Ok:          return "ok";
    case Dht11Status::NoResponse:  return "no_response";
    case Dht11Status::LineLow:     return "line_low";
    case Dht11Status::Timing:      return "timing";
    case Dht11Status::Checksum:    return "checksum";
    case Dht11Status::TooSoon:     return "too_soon";
    case Dht11Status::InvalidPin:  return "invalid_pin";
    case Dht11Status::Unsupported: return "unsupported";
    case Dht11Status::InvalidData: return "invalid_data";
    default:                      return "io_error";
    }
}

void printTenths(int value) {
    if (value < 0) { Serial.print('-'); value = -value; }
    Serial.print(value / 10);
    Serial.print('.');
    Serial.print(value % 10);
}

void setup() {
    Serial.begin(115200);
    delay(1200);  // Give the sensor time to initialise after power-on.
}

void loop() {
    Dht11Status status = RouterSketch::readDht11(dataPin, lastGood);
    unsigned long now = millis();
    if (status == Dht11Status::Ok) {
        haveReading = true;
        ageTickMs = now;
        ageSeconds = 0;
    } else if (haveReading) {
        unsigned long elapsed = (now - ageTickMs) / 1000;
        ageTickMs += elapsed * 1000;
        ageSeconds += elapsed;
    }

    Serial.print("DHT11 {\"state\":\"");
    Serial.print(stateName(status));
    Serial.print('"');
    if (haveReading) {
        Serial.print(",\"temperature_c\":");
        printTenths(lastGood.temperatureTenths);
        Serial.print(",\"humidity_pct\":");
        printTenths(lastGood.humidityTenths);
        Serial.print(",\"age_s\":");
        Serial.print(ageSeconds);
    }
    Serial.println("}");
    delay(intervalMs);
}
