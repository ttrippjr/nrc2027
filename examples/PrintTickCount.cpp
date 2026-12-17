#include "drive_system.h"
#include "bluetooth.h"

DriveSystem ds(
    { .a = 6, .b = 5 }, // left encoder pins
    { .a = 10, .b = 9 } // right encoder pins
);

void setup(void){
    Wire.begin();
    Serial.begin(115200);

    ds.begin(4, 1);
}

void loop(void){
    Serial.print(ds.getLeftTicks());
    Serial.print("\t");
    Serial.print(ds.getRightTicks());
    Serial.print("\n");
}