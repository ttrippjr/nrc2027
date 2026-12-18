#include "motor.h"
void Motor::begin(Adafruit_MotorShield &AFMS, int port){
    motor = AFMS.getMotor(port);
    
    //this allows motor to move later on
    backward();
    forward();

    setPWM(0);

    Serial.print("Motor ");
    Serial.print(port);
    Serial.println(" Initiated");
}

void Motor::setPWM(int pwm){
    if (pwm > 255) pwm = 255;
    if (pwm < 0) pwm = 0;
    
    this->pwm = pwm;
    motor->setSpeed(pwm);
}

int Motor::getPWM(){
    return pwm;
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