#include "encoder.h"



Encoder::Encoder(int a, int b, bool r) : pin_A(a), pin_B(b), ticks(0), is_reversed(r){
  /**
    * @brief constructor for encoder, sets up interrupt and pins
    * @param pinA encoder pin A
    * @param pinB encoder pin B
    */

 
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

float Encoder::getDistance(){
  noInterrupts();
  long current_ticks = ticks;
  interrupts();  
  
  return current_ticks / TICKSPERMILLIMETER;
}

void Encoder::resetDistance(){
  noInterrupts();
  ticks = 0;
  interrupts();
}

