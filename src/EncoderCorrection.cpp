#include "robot.h"

static bool upHeld = false;
static bool downHeld = false;
static bool leftHeld = false;
static bool rightHeld = false;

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

        setGoalVelocity(throttle + turn, throttle - turn);
    }

    //bt.printf("L: %d\t| F: %d\t| R: %d\n", ps.getLeftDistance(), ps.getFrontDistance(), ps.getRightDistance());

    if (getLeftVelocity() + getRightVelocity() == 0){
        ds.resetTicks();
    }else{
        Serial.printf("Lticks: %d\tRticks: %d\n", ds.getLeftTicks(), ds.getRightTicks());
    }
    //bt.printf("L: %d\t| F: %d\n", ds.getLeftTicks(), ds.getLeftTicks());
}