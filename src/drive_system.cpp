#include "drive_system.h"

DriveSystem* DriveSystem::instance = nullptr;

DriveSystem::DriveSystem(
    DriveSystemEncoderPins l_pins,
    DriveSystemEncoderPins r_pins
) 
    : AFMS()
    , l_encoder(l_pins.a, l_pins.b, false)
    , r_encoder(r_pins.a, r_pins.b, true) 
{} 

void DriveSystem::begin(int l_port, int r_port){
    instance = this;

    attachInterrupt(
        digitalPinToInterrupt(l_encoder.getA()),
        lInterruptHandler,
        RISING
    );

    attachInterrupt(
        digitalPinToInterrupt(r_encoder.getA()),
        rInterruptHandler,
        RISING
    );

    AFMS = Adafruit_MotorShield();
    if (!AFMS.begin()) {
        Serial.println("Could not find Motor Shield. Check wiring.");
        while (1);
    };

    l_motor.begin(AFMS, l_port);
    r_motor.begin(AFMS, r_port);
}

//Encoders
void DriveSystem::lInterruptHandler() {
    if (instance)
        instance->l_encoder.tick();
}

void DriveSystem::rInterruptHandler() {
    if (instance)
        instance->r_encoder.tick();
}

void DriveSystem::resetTicks(){
    l_encoder.reset();
    r_encoder.reset();
}

float DriveSystem::getLeftTicks(){
    return l_encoder.getTicks();
}

float DriveSystem::getRightTicks(){
    return r_encoder.getTicks();
}

//Movement
void DriveSystem::driveForward(int l, int r){
    r_motor.forward();
    l_motor.forward();

    l_motor.setSpeed(l);
    r_motor.setSpeed(r);
}

void DriveSystem::driveBackward(int l, int r){
    l_motor.backward();
    r_motor.backward();

    l_motor.setSpeed(l);
    r_motor.setSpeed(r);
}

void DriveSystem::turnLeft(int l, int r){
    r_motor.forward();
    l_motor.backward();

    l_motor.setSpeed(l);
    r_motor.setSpeed(r);
}

void DriveSystem::turnRight(int l, int r){
    l_motor.forward();
    r_motor.backward();

    l_motor.setSpeed(l);
    r_motor.setSpeed(r);
}

void DriveSystem::stop(){
    l_motor.stop();
    r_motor.stop();
}