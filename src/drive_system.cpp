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
void DriveSystem::setWheelVelocity(int l, int r){
    l_motor.setSpeed(abs(l));
    r_motor.setSpeed(abs(r));

    if (r > 0) {
        r_motor.forward();
    } else if (r < 0) {
        r_motor.backward();
    } else {
        r_motor.stop();
    }

    if (l > 0) {
        l_motor.forward();
    } else if (l < 0) {
        l_motor.backward();
    } else {
        l_motor.stop();
    }
}

void DriveSystem::setWheelVelocity(int speed)   { setWheelVelocity(speed, speed); }
void DriveSystem::driveForward(int l, int r)    { setWheelVelocity(abs(l), abs(r)); }
void DriveSystem::driveBackward(int l, int r)   { setWheelVelocity(-abs(l), -abs(r)); }
void DriveSystem::turnLeft(int l, int r)        { setWheelVelocity(-abs(l), abs(r)); }
void DriveSystem::turnRight(int l, int r)       { setWheelVelocity(abs(l), -abs(r)); }
void DriveSystem::stop()                        { setWheelVelocity(0, 0); }