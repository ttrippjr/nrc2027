#include "driveSystem.h"



DriveSystem::DriveSystem() : AFMS(), l_encoder(A2, A0, false), r_encoder(A3, A1, true) {} 
// In order to ensure that all objects are constructed before they are accessed


// RIGHT ENCODER SHOULD BE PROGRAMATICALLY REVERSED!!!!!!

void DriveSystem::begin(int port1, int port2){
    /**
     * @brief Instantiantiazes the DriveSystem, make sure all motors can be interacted with
     * @param port1 The port that the first motor is plugged into in the Motor shield
     * @param port2 The port that the second motor is plugged into in the Motor shield
     */
    AFMS = Adafruit_MotorShield();
    if (!AFMS.begin()) {
        Serial.println("Could not find Motor Shield. Check wiring.");
        while (1);
    };

    l_motor.begin(AFMS, port1);
    r_motor.begin(AFMS, port2);


}

void DriveSystem::l_encoderInterrupt(){
    l_encoder.tick();
}

void DriveSystem::r_encoderInterrupt(){
    r_encoder.tick();
}

void DriveSystem::resetDistance(){
    l_encoder.resetDistance();
    r_encoder.resetDistance();

}

void DriveSystem::moveStraight(int spd){
    move(spd, spd);
}

void DriveSystem::moveBack(int spd){
    move(-spd, -spd);
}

void DriveSystem::stop(){
    l_motor.stop();
    r_motor.stop();
}

float DriveSystem::getLeftDistance(){
    return l_encoder.getDistance();
}

float DriveSystem::getRightDistance(){
    return r_encoder.getDistance();
}

float DriveSystem::getDistanceTraveled(){
    return (abs(getLeftDistance()) + abs(getRightDistance())) / 2; 
}

void DriveSystem::move(int l, int r){
    // DO NOT PUT ANY LOGGING CODE IN HERE!!!! DELAY WILL MAKE ROBOT DERAIL!!!!

    l_motor.setSpeed(abs(l));
    r_motor.setSpeed(abs(r));
    

    if (l > 0)
        l_motor.forward();
    else
        l_motor.backward();

    if (r > 0)
        r_motor.forward();
    else
        r_motor.backward();
}

// Turn is a blocking loop. It is called once, and 
// will hold the process until the turn is finished.
void DriveSystem::turn(double distance, int spd, int dir){
    
    float leftDistance = getLeftDistance();
    float rightDistance = getRightDistance();

    float correction = (leftDistance - rightDistance) / 2;

    float distanceTravelled = 0;
    

    while (distanceTravelled < distance){
        distanceTravelled = getDistanceTraveled();
        Serial.print("Distance Traveled: ");
        Serial.println(distanceTravelled);
        
        move(spd * -dir - correction, spd * dir + correction);
    }

}
