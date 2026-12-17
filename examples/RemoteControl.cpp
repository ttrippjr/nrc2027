#include "drive_system.h"
#include "bluetooth.h"

Bluetooth bt;
DriveSystem ds(
    { .a = 6, .b = 5 }, // left encoder pins
    { .a = 10, .b = 9 } // right encoder pins
);

void setup(void){
    Wire.begin();
    Serial.begin(115200);

    ds.begin(4, 1);
    bt.begin();
}

void loop(void){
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
}