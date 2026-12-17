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

        if (pressed){
            if(button == B_UP) ds.driveForward(100, 100);
            if(button == B_RIGHT) ds.turnRight(100, 100);
            if(button == B_LEFT) ds.turnLeft(100, 100);
            if(button == B_DOWN) ds.driveBackward(100, 100);
        }else{
            ds.stop();
        }
    }

}