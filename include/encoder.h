#include <Adafruit_MotorShield.h>

#ifndef ENCODER_H
#define ENCODER_H

#define TICKSPERMILLIMETER 2.38732415

class Encoder{
     /**
     * A class which represents the encoder, allowing us to 
     * measure how much the motors have traveled and correct the robot's movement.
     */
    private:
        volatile long ticks = 0;
        bool is_reversed = 0;
        int pin_A;
        int pin_B;
    
    public:
        Encoder(int a, int b, bool r);
        void tick();
        long getTicks();



        float getDistance();
        void resetDistance();        

};

#endif