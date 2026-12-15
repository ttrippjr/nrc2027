#include "motor.h"
void Motor::begin(Adafruit_MotorShield &AFMS, int port){
    motor = AFMS.getMotor(port);
    
    //this allows motor to move later on
    backward();
    forward();

    setSpeed(0);

    Serial.print("Motor ");
    Serial.print(port);
    Serial.println(" Initiated");
}

void Motor::setSpeed(int speed){
    if (speed > 255) speed = 255;
    if (speed < 0) speed = 0;
    
    this->speed = speed;
    motor->setSpeed(speed);
}

int Motor::getSpeed(){
    return speed;
}

void Motor::forward(){
    motor->run(FORWARD);
}

void Motor::backward(){
    motor->run(BACKWARD);
}

void Motor::stop(){
    motor->run(RELEASE);
}