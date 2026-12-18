#ifndef ROBOT_H
#define ROBOT_H

#include "bluetooth.h"
#include "proximity_system.h"
#include "drive_system.h"

static const int TOP_SPEED = 200;
static const int WHEEL_DAMP_WEIGHT = 4;
static int l_goal_pwm = 0;
static int r_goal_pwm = 0;
static float l_pwm = 0;
static float r_pwm = 0;

Bluetooth bt;
ProximitySystem ps(
    { .xshut = 11, .addr = 0x30 }, // left sensor pins
    { .xshut = 12, .addr = 0x31 }, // front sensor pins
    { .xshut = 13, .addr = 0x32 }  // right sensor pins
);
DriveSystem ds(
    { .a = 6, .b = 5 }, // left encoder pins
    { .a = 10, .b = 9 } // right encoder pins
);
static unsigned long last_micros;
static float dt = 0;

inline void damp(float& current, int goal, float weight, float dt) {
    float diff = goal - current;
    if (abs(diff) < 0.5f) {
        current = goal;
    } else {
        float alpha = 1.0f - exp(-weight * dt);
        current += diff * alpha;
    }
}

inline void setGoalVelocity(int l, int r){
    int l_speed = TOP_SPEED - (TOP_SPEED * 0.05);
    l_goal_pwm = constrain(l, -l_speed, l_speed); 
    r_goal_pwm = constrain(r, -TOP_SPEED, TOP_SPEED);
}

inline int getLeftVelocity(){
    return r_pwm;
}

inline int getRightVelocity(){
    return l_pwm;
}

inline void robotBegin() {
    Wire.begin();
    Serial.println("Starting...") ;

    bt.begin();
    ps.begin();
    ds.begin(4, 1);
    
    last_micros = micros(); 
}

inline void robotUpdate() {
    unsigned long now = micros(); 
    dt = (now - last_micros) / 1000000.0f; 
    last_micros = now; 

    damp(l_pwm, l_goal_pwm, WHEEL_DAMP_WEIGHT, dt);
    damp(r_pwm, r_goal_pwm, WHEEL_DAMP_WEIGHT, dt);
    ds.setWheelVelocity(round(l_pwm), round(r_pwm));

    ps.update(); 
}

#endif