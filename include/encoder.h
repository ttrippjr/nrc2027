#ifndef ENCODER_H
#define ENCODER_H

#include <Adafruit_MotorShield.h>

#define TICKSPERMILLIMETER 2.38732415

class Encoder{
    private:
        volatile long ticks;
        int pin_A;
        int pin_B;
        bool is_reversed;
    
    public:
        Encoder(int a, int b, bool r);

        int getA();
        int getB();

        void tick();
        long getTicks();
        void reset();        

};

#endif