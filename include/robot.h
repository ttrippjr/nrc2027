#ifndef ROBOT_H
#define ROBOT_H

#include "bluetooth.h"
#include "proximity_system.h"
#include "drive_system.h"

Bluetooth bt;
ProximitySystem ps(
    { .xshut = 11, .addr = 0x30 }, // left sensor pins
    { .xshut = 12, .addr = 0x31 }, // front sensor pins
    { .xshut = 13, .addr = 0x32 }  // right sensor pins
);
DriveSystem ds(
    { .a = 6, .b = 5 }, // left encoder pins
    { .a = 10, .b = 9 } // right encoder pins
);
static unsigned long last_micros;
static float dt = 0;

inline void robotBegin() {
    Wire.begin();
    Serial.println("Starting...") ;

    bt.begin();
    ps.begin();
    ds.begin(4, 1);
    
    last_micros = micros(); 
}

inline void robotUpdate() {
    unsigned long now = micros(); 
    dt = (now - last_micros) / 1000000.0f; 
    last_micros = now; 

    ps.update(); 
}

inline void damp(float& current, int goal, float weight, float dt) {
    float diff = goal - current;
    if (abs(diff) < 0.5f) {
        current = goal;
    } else {
        float alpha = 1.0f - exp(-weight * dt);
        current += diff * alpha;
    }
}

#endif