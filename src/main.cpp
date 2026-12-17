#include "robot.h"

void setup(void){
    Serial.begin(115200);
    // while ( !Serial ) delay(10);

    robotBegin();
}

void loop(void){
    robotUpdate();

    ButtonPress b = bt.read();
    if (b.is_valid){
        int button = b.num;
        bool pressed = b.pressed;

        Serial.print("Button ");
        Serial.print(button);
        if (pressed) {
            Serial.print(" pressed.");
        }
        else{
            Serial.print(" released.");
        }
        Serial.print("\n");

        if (pressed && button == 1){
            ds.driveForward(100, 100);
        }else{
            ds.stop();
        }
    }
    
    Serial.print(F("L: ")); Serial.print(ps.getLeftDistance());
    Serial.print(F(" mm | F: ")); Serial.print(ps.getFrontDistance());
    Serial.print(F(" mm | R: ")); Serial.print(ps.getRightDistance());
    Serial.println(F(" mm"));

    Serial.print(ds.getLeftTicks());
    Serial.print("\t");
    Serial.print(ds.getRightTicks());
    Serial.print("\n");

}