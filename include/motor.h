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
constexpr int EN12 = 6;  // enable first motor
constexpr int a1 = 4;  // forward driver
constexpr int a2 = 5;  // backward driver

// MOTOR 2
constexpr int EN34 = 1;  // enable second motor
constexpr int a3 = 42;     // forward driver
constexpr int a4 = 2;     // backward driver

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