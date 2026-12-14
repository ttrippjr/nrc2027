#include "Robot.h"

// ####################################################################
// Change the name below to a school appropriate unique name of your choice,
// keeping the "" around the name.  For example:
// const char *ROBOT_NAME = "Bay Path Robot";
// ####################################################################
const char *ROBOT_NAME = "Autonomous Control";


// ####################################################################
// The following comments outline the motorcontrols you have 
// access to within this project.  You can call these funtions
// within setup or loop depending on whether you want it to repeat!
//
// speed can be any valued between 0 and 255 but you will find small numbers
// do not produce enough electricity to move the motors.  Use 100 (slow) 
// and 255 (full speed) as starting points and adjust from there!
//
// ####################################################################
//   driveForward(speed)        drives both wheels forward at a set speed    
//   driveBackward(speed)       drives both wheels backwards at a set speed 
//   driveLeftForward(speed)    drives the LEFT WHEEL forward at a set speed
//   driveRightForward(speed)   drives the RIGHT WHEEL forward at a set speed
//   turnLeft(speed)            turns the robot counterclockwise at a set speed
//   turnRight(speed)           turns the robot clockwise at a set speed
//   stopMotors()               stops all motors 

// ####################################################################
// The following comments outline the sensor data you have 
// access to within this project.  You can call these funtions
// within setup or loop depending on whether you want it to repeat!
// ####################################################################
//   getLeftDistance()          distance to the nearest object on the left
//   getFrontDistance()         distance to the nearest object in front
//   getRightDistance()         distance to the nearest object on the right
//   printDistances()           prints left/front/right to the Serial Monitor for debugging purposes

void setup()
{
  robotSetup(ROBOT_NAME);   // DO NOT REMOVE
}

void loop()
{
  robotUpdate(); // DO NOT REMOVE -- must be the first line of loop()

  // Write your Autonomous Maze Solving Algorithm below
  
  


  // Do not add/edit anything below this line...
}
