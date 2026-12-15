#ifndef DRIVESYSTEM_H
#define DRIVESYSTEM_H

#include "motor.h"
#include "encoder.h"

#define L_ENCODER_A A2
#define R_ENCODER_A A3
#define L_ENCODER_B A0
#define R_ENCODER_B A1

class DriveSystem{
    private:
        Adafruit_MotorShield AFMS;

        Motor l_motor;
        Motor r_motor;
        Encoder l_encoder;
        Encoder r_encoder;
        

    public:
        DriveSystem();
        
        void begin(int l_port, int r_port);
        
        // Encoders
        void lEncoderInterrupt();
        void rEncoderInterrupt();

        void resetDistance();
        float getLeftDistance();
        float getRightDistance();

        // Movement
        void driveForward(int l, int r);
        void driveBackward(int l, int r);
        void turnLeft(int l, int r);
        void turnRight(int l, int r);

        void stop();

};

#endif