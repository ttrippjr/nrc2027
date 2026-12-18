#ifndef DRIVESYSTEM_H
#define DRIVESYSTEM_H

#include "motor.h"
#include "encoder.h"

struct DriveSystemEncoderPins {
    int a;
    int b;
};

class DriveSystem{
    private:
        Adafruit_MotorShield AFMS;

        Motor l_motor;
        Motor r_motor;
        Encoder l_encoder;
        Encoder r_encoder;
        
        static DriveSystem* instance;
        static void lInterruptHandler();
        static void rInterruptHandler();

    public:
        DriveSystem(
            DriveSystemEncoderPins l_pins, 
            DriveSystemEncoderPins r_pins
        );
        
        void begin(int l_port, int r_port);
        
        // Encoders
        void resetTicks();
        float getLeftTicks();
        float getRightTicks();

        // Movement
        void setWheelVelocity(int l, int r);
        void setWheelVelocity(int speed);

        void driveForward(int l, int r);
        void driveBackward(int l, int r);
        void turnLeft(int l, int r);
        void turnRight(int l, int r);
        void stop();

};

#endif