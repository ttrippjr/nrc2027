#include "motor.h"
#include "encoder.h"

#ifndef DRIVESYSTEM_H
#define DRIVESYSTEM_H

#define LEFT_ENCODER_A A2 //(yellow)
#define RIGHT_ENCODER_A A3 //(yelloow)
#define LEFT_ENCODER_B A0 //(white)
#define RIGHT_ENCODER_B A1 //(white)

class DriveSystem{
    /**
     * Class for handling movement of the Robot as a whole, two motors and two encoders to report movement data.
     * Contains methods for moving forwards, backwards, turning, and setting the speed of the robot.
     */
    private:
        Adafruit_MotorShield AFMS;

        Motor l_motor;
        Motor r_motor;
        Encoder l_encoder;
        Encoder r_encoder;

        //helper to quickly set motor speeds separately from desired speeds
        void move(int l, int r);
        

    public:
        DriveSystem();
        
        // State
        void begin(int port1, int port2);
        void l_encoderInterrupt();
        void r_encoderInterrupt();
        
        void resetDistance();

        float getDistanceTraveled();
        float getLeftDistance();
        float getRightDistance();

        // Movement

        void moveStraight(int spd);
        void moveBack(int spd);

        void turn(double distance, int spd, int dir);

        void stop();

};

#endif