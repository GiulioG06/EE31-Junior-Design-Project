#ifndef MOTOR_H
#define MOTOR_H

#include "goBeyond.h"


// defines for motor control pins
  // MOTOR 1
  #define EN12 18  // enable first motor
  #define a1 3  // forward driver
  #define a2 8  // backward driver

  // MOTOR 2
  #define EN34 41  // enable second motor
  #define a3 42     // forward driver
  #define a4 2     // backward driver


void motor_setup();
void configPinModes();
void motorPinReset();
void driveBackward(int pwm);
void driveForward(int pwm);
void driveStop();
void driveSpin(int pwm, bool dir);
void spinAngle(bool dir, int angle);


#endif