/*
 * motor.h
 * EE31 Junior Design Project
 * 
 * Defines pins and functions needed for reading the collision avoidance sensor. 
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

#ifndef MOTOR_H
#define MOTOR_H

#include <Arduino.h>

// Define which ESP32 pins we use for motor control
// MOTOR 1
#define EN12 18  // Enable first motor
#define a1 3  // Forward driver
#define a2 8  // Backward driver

// MOTOR 2
#define EN34 41  // Enable second motor
#define a3 42     // Forward driver
#define a4 2     // Backward driver

// Movement functions
void motor_setup();
void configPinModes();
void motorPinReset();
void driveBackward(int pwm);
void driveForward(int pwm);
void driveStop();
void driveSpin(int pwm, bool dir);
void spinAngle(bool dir, int angle);
void steerLeft(int pwm, int diff);
void steerRight(int pwm, int diff);

#endif