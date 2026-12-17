#include "proximity_system.h"

ProximitySystem::ProximitySystem(
    ProximitySystemSensorPins l_pins, 
    ProximitySystemSensorPins f_pins, 
    ProximitySystemSensorPins r_pins
)
    : l_sensor(-1, -1)
    , f_sensor(-1, -1)
    , r_sensor(-1, -1)
    , l_dist(-1)
    , f_dist(-1)
    , r_dist(-1)
    , l_pins(l_pins)
    , f_pins(f_pins)
    , r_pins(r_pins)
{} 

void ProximitySystem::initSensor(Adafruit_VL53L1X &sensor, uint8_t xshut, uint8_t addr, const char* name) {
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

void ProximitySystem::updateSensor(Adafruit_VL53L1X &sensor, int16_t &distanceOut) {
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

void ProximitySystem::begin(){
    pinMode(l_pins.xshut, OUTPUT); digitalWrite(l_pins.xshut, LOW);
    pinMode(f_pins.xshut, OUTPUT); digitalWrite(f_pins.xshut, LOW);
    pinMode(r_pins.xshut, OUTPUT); digitalWrite(r_pins.xshut, LOW);
    delay(10);

    /////////////////////////////////////////////////////////////////////////////
    // take a look at this later, because we may be calling begin for wire within the main sketch centrally. 
    // find if we should move/remove this, and where setClock should go.
    /////////////////////////////////////////////////////////////////////////////
    Wire.begin();
    Wire.setClock(400000); // 100000

    initSensor(l_sensor, l_pins.xshut, l_pins.addr, "Left");
    initSensor(f_sensor, f_pins.xshut, f_pins.addr, "Front");
    initSensor(r_sensor, r_pins.xshut, r_pins.addr, "Right");

    Serial.println(F("Sensors initialized"));
}

void ProximitySystem::update(){
    //update distance readings within ps class, maybe make it so it only updates upon request (like when taking a reading?)
    updateSensor(l_sensor, l_dist);
    updateSensor(f_sensor, f_dist);
    updateSensor(r_sensor, r_dist);
}

int ProximitySystem::getLeftDistance(){
    return l_dist;
}

int ProximitySystem::getFrontDistance(){
    return f_dist;
}

int ProximitySystem::getRightDistance(){
    return r_dist;
}
        