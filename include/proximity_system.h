#ifndef PROXIMITYSYSTEM_H
#define PROXIMITYSYSTEM_H

#include <Wire.h>
#include "Adafruit_VL53L1X.h"

struct ProximitySystemSensorPins {
    int xshut;
    int addr;
};

class ProximitySystem{
    private:
        Adafruit_VL53L1X l_sensor;
        Adafruit_VL53L1X f_sensor;
        Adafruit_VL53L1X r_sensor;

        int16_t l_dist;
        int16_t f_dist;
        int16_t r_dist;

        ProximitySystemSensorPins l_pins;
        ProximitySystemSensorPins f_pins;
        ProximitySystemSensorPins r_pins;

        void initSensor(Adafruit_VL53L1X &sensor, uint8_t xshut, uint8_t addr, const char* name);
        void updateSensor(Adafruit_VL53L1X &sensor, int16_t &distanceOut);

    public:
        ProximitySystem(
            ProximitySystemSensorPins l_pins, 
            ProximitySystemSensorPins f_pins, 
            ProximitySystemSensorPins r_pins
        );
        
        void begin();
        void update();

        int getLeftDistance();
        int getFrontDistance();
        int getRightDistance();
        

};

#endif