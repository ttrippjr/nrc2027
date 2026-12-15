#include "driveSystem.h"

DriveSystem::DriveSystem() 
    : AFMS()
    , l_encoder(L_ENCODER_A, L_ENCODER_B, false)
    , r_encoder(R_ENCODER_A, R_ENCODER_B, true) 
{} 

void DriveSystem::begin(int l_port, int r_port){
    AFMS = Adafruit_MotorShield();
    if (!AFMS.begin()) {
        Serial.println("Could not find Motor Shield. Check wiring.");
        while (1);
    };

    l_motor.begin(AFMS, l_port);
    r_motor.begin(AFMS, r_port);
}

//Encoders
void DriveSystem::lEncoderInterrupt(){
    l_encoder.tick();
}

void DriveSystem::rEncoderInterrupt(){
    r_encoder.tick();
}

void DriveSystem::resetDistance(){
    l_encoder.resetDistance();
    r_encoder.resetDistance();
}

float DriveSystem::getLeftDistance(){
    return l_encoder.getDistance();
}

float DriveSystem::getRightDistance(){
    return r_encoder.getDistance();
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

void DriveSystem::stop(){
    l_motor.stop();
    r_motor.stop();
}