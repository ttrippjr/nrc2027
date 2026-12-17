#include <Wire.h>
#include "Adafruit_VL53L1X.h"

#define XSHUT_LEFT  11
#define XSHUT_FRONT 12
#define XSHUT_RIGHT 13

#define ADDR_LEFT 0x30
#define ADDR_FRONT 0x31
#define ADDR_RIGHT 0x32

Adafruit_VL53L1X l_sensor = Adafruit_VL53L1X(-1, -1);
Adafruit_VL53L1X f_sensor = Adafruit_VL53L1X(-1, -1);
Adafruit_VL53L1X r_sensor = Adafruit_VL53L1X(-1, -1);

int16_t l_dist = -1;
int16_t f_dist = -1;
int16_t r_dist = -1;

void initSensor(Adafruit_VL53L1X &sensor, uint8_t xshut, uint8_t addr, const char* name) {
    digitalWrite(xshut, HIGH);
    delay(10); 

    if (!sensor.begin(addr, &Wire)) {
        Serial.print(name);
        Serial.print(F(" init failed! Status: "));
        Serial.println(sensor.vl_status);
        while (1) delay(10);
    }

    sensor.VL53L1X_SetDistanceMode(1);
    sensor.setTimingBudget(20); 

    if (!sensor.startRanging()) {
        Serial.print(name);
        Serial.print(F(" ranging failed! Status: "));
        Serial.println(sensor.vl_status);
        while (1) delay(10);
    }
}

void updateSensor(Adafruit_VL53L1X &sensor, int16_t &distanceOut) {
    if (sensor.dataReady()) {
        uint8_t status = 0;
        sensor.VL53L1X_GetRangeStatus(&status);
        int16_t reading = sensor.distance();

        if (status == 0 && reading != -1) {
            distanceOut = reading;
        }

        sensor.clearInterrupt();
    }
}

void setup() {
    Serial.begin(115200);
    uint32_t t0 = millis();
    while (!Serial && (millis() - t0 < 3000)) {
        delay(10);
    }

    pinMode(XSHUT_LEFT, OUTPUT);  digitalWrite(XSHUT_LEFT, LOW);
    pinMode(XSHUT_FRONT, OUTPUT); digitalWrite(XSHUT_FRONT, LOW);
    pinMode(XSHUT_RIGHT, OUTPUT); digitalWrite(XSHUT_RIGHT, LOW);
    delay(10);

    Wire.begin();
    Wire.setClock(400000); // 100000

    initSensor(l_sensor, XSHUT_LEFT, ADDR_LEFT, "Left");
    initSensor(f_sensor, XSHUT_FRONT, ADDR_FRONT, "Front");
    initSensor(r_sensor, XSHUT_RIGHT, ADDR_RIGHT, "Right");

    Serial.println(F("Sensors initialized"));
}

void loop() {
    updateSensor(l_sensor, l_dist);
    updateSensor(f_sensor, f_dist);
    updateSensor(r_sensor, r_dist);

    Serial.print(F("L: ")); Serial.print(l_dist);
    Serial.print(F(" mm | F: ")); Serial.print(f_dist);
    Serial.print(F(" mm | R: ")); Serial.print(r_dist);
    Serial.println(F(" mm"));
}
