#include "proximity_system.h"

ProximitySystem ps(
    ProximitySystemSensorPins{ //left
        .xshut = 11,
        .addr = 0x30
    },
    ProximitySystemSensorPins{ //front
        .xshut = 12,
        .addr = 0x31
    },
    ProximitySystemSensorPins{ //right
        .xshut = 13,
        .addr = 0x32
    }
);

void setup() {
    Serial.begin(115200);
    while ( !Serial ) delay(10);
    
    ps.begin();
}

void loop() {
    //update distance readings within ps class, maybe make it so it only updates upon request (like when taking a reading?)
    ps.update();
    
    Serial.print(F("L: ")); Serial.print(ps.getLeftDistance());
    Serial.print(F(" mm | F: ")); Serial.print(ps.getFrontDistance());
    Serial.print(F(" mm | R: ")); Serial.print(ps.getRightDistance());
    Serial.println(F(" mm"));
}
