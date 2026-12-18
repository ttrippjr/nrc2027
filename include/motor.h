#ifndef MOTOR_H
#define MOTOR_H

#include <Adafruit_MotorShield.h>

class Motor{
    private:
        Adafruit_DCMotor* motor;
        int pwm;
    
    public:
        Motor() = default;
        void begin(Adafruit_MotorShield &AFMS, int port);
        
        void setPWM(int pwm);
        int getPWM();

        void forward();
        void backward();
        void stop();
};

#endif