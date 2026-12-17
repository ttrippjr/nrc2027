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

inline void robotBegin() {
    Wire.begin();
    Serial.println("Starting...") ;

    bt.begin();
    ps.begin();
    ds.begin(4, 1);
}

inline void robotUpdate() {
    ps.update();
}

#endif