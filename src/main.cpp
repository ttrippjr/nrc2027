#include "driveSystem.h"
#include "bluetooth.h"

Bluetooth bt;
DriveSystem ds;

void left_interrupt(){
  ds.l_encoderInterrupt();
}

void right_interrupt(){
  ds.r_encoderInterrupt();
}

void setup(void){
  Serial.begin(115200);
  while ( !Serial ) delay(10);   // for nrf52840 with native usb

  Wire.begin();
  Serial.println("Starting...") ;

  ds.begin(4, 1);
  bt.begin();

  attachInterrupt(digitalPinToInterrupt(LEFT_ENCODER_A), left_interrupt, RISING);
  attachInterrupt(digitalPinToInterrupt(RIGHT_ENCODER_A), right_interrupt, RISING);
  //delay(10000);
  //robot.auto();
}

void loop(void){
  ButtonPress b = bt.read();
  if (!b.is_valid) return;

  int button = b.num;
  bool pressed = b.pressed;

  Serial.print("Button ");
  Serial.print(button);
  if (pressed) {
    Serial.print(" pressed.");
  }
  else{
    Serial.print(" released.");
  }
  Serial.print("\n");

  if (pressed && button == 1){
    ds.moveStraight(100);
  }else{
    ds.stop();
  }
}