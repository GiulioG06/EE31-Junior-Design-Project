#ifndef MOTORDRIVER_H
#define MOTORDRIVER_H

#include <Arduino.h>

// defines for motor control pins
  // MOTOR 1 --- Left Motor
  #define EN12 18  // enable first motor
  #define a1 3     // forward driver
  #define a2 8     // backward driver

  // MOTOR 2 --- Right Motor
  #define EN34 41  // enable second motor
  #define a3 42    // forward driver
  #define a4 2     // backward driver

void motor_setup();
void configPinModes();
void driveStop();
void driveForward(int pwm);
void driveBackward(int pwm);

void steerLeft(int pwm, int turn);
void steerRight(int pwm, int turn);

void turnLeft(int pwm, int angle);
void turnRight(int pwm, int angle);



#endif