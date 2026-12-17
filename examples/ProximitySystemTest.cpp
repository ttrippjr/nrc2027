#include "proximity_system.h"

ProximitySystem ps(
    { .xshut = 11, .addr = 0x30 }, //left sensor pins
    { .xshut = 12, .addr = 0x31 }, //front sensor pins
    { .xshut = 13, .addr = 0x32 }  //right sensor pins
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
