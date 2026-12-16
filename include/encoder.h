#ifndef ENCODER_H
#define ENCODER_H

#include <Adafruit_MotorShield.h>

#define TICKSPERMILLIMETER 2.38732415

class Encoder{
    private:
        volatile long ticks = 0;
        bool is_reversed = false;
        int pin_A;
        int pin_B;
    
    public:
        Encoder(int a, int b, bool r);

        int getA();
        int getB();

        void tick();
        long getTicks();
        void reset();        

};

#endif