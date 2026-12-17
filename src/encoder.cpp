#include "encoder.h"

Encoder::Encoder(int a, int b, bool is_reversed) 
    : ticks(0)
    , pin_A(a)
    , pin_B(b)
    , is_reversed(is_reversed)
{
    pinMode(pin_A, INPUT_PULLUP);
    pinMode(pin_B, INPUT_PULLUP);
}

void Encoder::tick(){
    if ((digitalRead(pin_B) && !is_reversed) || (!digitalRead(pin_B) && is_reversed)) {
        // pin_B is if the motor is going forward or backwards
        // is_reversed is refferring to the orientation of the wheel 
        ticks++;
    }
    else{
        ticks--;
    }
}
  
long Encoder::getTicks() {
    noInterrupts();
        long current_ticks = ticks;
    interrupts();
    return current_ticks;
}

void Encoder::reset(){
    noInterrupts();
    ticks = 0;
    interrupts();
}

int Encoder::getA(){
    return pin_A;
}

int Encoder::getB(){
    return pin_B;
}