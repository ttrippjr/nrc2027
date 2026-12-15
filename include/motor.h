#ifndef MOTOR_H
#define MOTOR_H

#include <Adafruit_MotorShield.h>

class Motor{
    private:
        Adafruit_DCMotor* motor;
        int speed;
    
    public:
        Motor() = default;
        void begin(Adafruit_MotorShield &AFMS, int port);
        
        void setSpeed(int speed);
        int getSpeed();

        void forward();
        void backward();
        void stop();
};

#endif