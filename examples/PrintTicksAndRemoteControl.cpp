#include "drive_system.h"
#include "bluetooth.h"

Bluetooth bt;
DriveSystem ds(
    { .a = 6, .b = 5 }, // left encoder pins
    { .a = 10, .b = 9 } // right encoder pins
);

void setup(void){
    Serial.begin(115200);
    // while ( !Serial ) delay(10);   // for nrf52840 with native usb

    Wire.begin();
    Serial.println("Starting...") ;

    ds.begin(4, 1);
    bt.begin();
    //delay(10000);
    //robot.auto();
}

void loop(void){
    ButtonPress b = bt.read();
    if (b.is_valid){
        int button = b.num;
        bool pressed = b.pressed;

        /*Serial.print("Button ");
        Serial.print(button);
        if (pressed) {
            Serial.print(" pressed.");
        }
        else{
            Serial.print(" released.");
        }
        Serial.print("\n");*/

        if (pressed && button == 1){
            ds.driveForward(100, 100);
        }else{
            ds.stop();
        }
    }

    Serial.print(ds.getLeftTicks());
    Serial.print("\t");
    Serial.print(ds.getRightTicks());
    Serial.print("\n");

}