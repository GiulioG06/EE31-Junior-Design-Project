#ifndef NEWMOTOR_H
#define NEWMOTOR_H

#include <Wire.h>
// #include 'Arduino.h'
#include "state.h"
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>


// ---I2c Pins ---
  constexpr int SDA_PIN = 8;
  constexpr int SCL_PIN = 9;

// defines for motor control pins
  // MOTOR 1 - left motor
  constexpr int EN12 = 6;  // enable first motor
  constexpr int a1 = 4;  // forward driver
  constexpr int a2 = 5;  // backward driver

  // MOTOR 2 - right motor
  constexpr int EN34 = 1;  // enable second motor
  constexpr int a3 = 42;     // forward driver
  constexpr int a4 = 2;     // backward driver



/*----------------------------------------------------------------
*                   MOTOR CONTROL FUNCTIONS
----------------------------------------------------------------*/
  // Calibration and angle tracking for gyroscope
void calibrateGyro();
void updateAngle();
// drive straight and turn function with gyroscope feedback
void driveStraight(State *s);
void turnToAngle(float angle);
void setMotors(int left, int right);
// digital write to motor pins directly
void stopMotors();
void motor_setup();
void configPinModes();
void motorPinReset();
void driveStop();
void driveForward(int pwm);
void driveBackward(int pwm);
void driveSpin(int pwm, bool dir);
void steerLeft(int pwm, int diff);
void steerRight(int pwm, int diff);

void newMotor_setup();


/// do not use
void spinAngle(bool dir, int angle);

void driveLeftMotor(int pwm);

void driveRightMotor(int pwm);







#endif