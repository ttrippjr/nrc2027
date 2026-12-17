#include "drive_system.h"
#include "bluetooth.h"

DriveSystem ds(DriveSystemEncoderPins{
    .l_A = 6, 
    .l_B = 5, 
    .r_A = 10, 
    .r_B = 9
});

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