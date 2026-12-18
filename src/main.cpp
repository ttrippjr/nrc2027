#include "robot.h"

#define TOP_SPEED 250
#define WHEEL_DAMP_WEIGHT 4

static bool upHeld = false;
static bool downHeld = false;
static bool leftHeld = false;
static bool rightHeld = false;

int l_goalspeed = 0;
int r_goalspeed = 0;
float l_currentspeed = 0;
float r_currentspeed = 0;

void setup(void){
    Serial.begin(115200);
    // while ( !Serial ) delay(10);

    robotBegin();
}

void loop(void){
    robotUpdate();

    ButtonPress b = bt.read();
    if (b.is_valid){
        int button = b.num;
        bool pressed = b.pressed;

        Serial.print("Button ");
        Serial.print(button);
        Serial.println(pressed ? " pressed." : " released.");

        int throttle = 0;
        int turn = 0;

        if (button == B_UP)    upHeld = pressed;
        if (button == B_DOWN)  downHeld = pressed;
        if (button == B_LEFT)  leftHeld = pressed;
        if (button == B_RIGHT) rightHeld = pressed;

        if (upHeld)    throttle += TOP_SPEED;
        if (downHeld)  throttle -= TOP_SPEED;
        if (rightHeld) turn += TOP_SPEED;
        if (leftHeld)  turn -= TOP_SPEED;

        l_goalspeed = constrain(throttle + turn, -TOP_SPEED, TOP_SPEED); 
        r_goalspeed = constrain(throttle - turn, -TOP_SPEED, TOP_SPEED);
    }

    Serial.print("l_currentspeed ");
    Serial.print(l_currentspeed);
    Serial.print(", r_currentspeed ");
    Serial.println(r_currentspeed);

    damp(l_currentspeed, l_goalspeed, WHEEL_DAMP_WEIGHT, dt);
    damp(r_currentspeed, r_goalspeed, WHEEL_DAMP_WEIGHT, dt);

    ds.setWheelVelocity(round(l_currentspeed), round(r_currentspeed));
}