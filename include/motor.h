#include <cstdint>
#include <Adafruit_MotorShield.h>

#ifndef MOTOR_H
#define MOTOR_H

class Motor{
     /**
     * A class which uses an Adafruit_DCMotor Object to provide simple methods
     * for moving, stopping, and setting the speed of the motor.
     */
    private:

        Adafruit_DCMotor* m_motor;
        void motor_setup();
    
    public:
        Motor() = default;
        void begin(Adafruit_MotorShield &AFMS, int port);
        
        void setSpeed(uint16_t speed);
        
        void forward();
        void backward();
        void stop();

};

#endif