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

void setup(void){
    Serial.begin(115200);
    // while ( !Serial ) delay(10);   // for nrf52840 with native usb

    Wire.begin();
    Serial.println("Starting...") ;

    bt.begin();
    ps.begin();
    ds.begin(4, 1);

    //delay(10000);
    //robot.auto();
}

void loop(void){
    ps.update();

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