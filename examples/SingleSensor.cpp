#include "Adafruit_VL53L1X.h"

#define XSHUT_1 13
#define XSHUT_2 12
#define XSHUT_3 11

Adafruit_VL53L1X vl53 = Adafruit_VL53L1X(XSHUT_3, -1);

void setup() {
    Serial.begin(115200);
    while ( !Serial ) delay(10);

    Serial.println(F("1. Serial started"));

    pinMode(XSHUT_1, OUTPUT); digitalWrite(XSHUT_1, LOW);
    pinMode(XSHUT_2, OUTPUT); digitalWrite(XSHUT_2, LOW);
    pinMode(XSHUT_3, OUTPUT); digitalWrite(XSHUT_3, LOW);

    Wire.begin();
    Serial.println(F("2. Wire started, calling vl53.begin()..."));

    if (!vl53.begin(0x29, &Wire)) {
        Serial.print(F("Error on init: "));
        Serial.println(vl53.vl_status);
        while (1) delay(10);
    }
    Serial.println(F("3. vl53.begin() OK!"));

    vl53.VL53L1X_SetDistanceMode(1);
    vl53.setTimingBudget(100);

    if (!vl53.startRanging()) {
        Serial.print(F("Couldn't start ranging: "));
        Serial.println(vl53.vl_status);
        while (1) delay(10);
    }
    Serial.println(F("4. Ranging started!"));
}

void loop() {
    if (vl53.dataReady()) {
        uint8_t status = 0;
        vl53.VL53L1X_GetRangeStatus(&status);
        int16_t distance = vl53.distance();

        if (distance != -1) {
            Serial.print(F("Distance: "));
            Serial.print(distance);
            Serial.print(F(" mm | Status: "));
            Serial.println(status);
        }
        vl53.clearInterrupt();
    }
}

