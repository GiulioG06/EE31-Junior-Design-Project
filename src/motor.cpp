#include "motor.h"


void motor_setup() {
  //Serial connection
  Serial.begin(115200);
  configPinModes();
}

/*Configuration of the GPIO modes*/
void configPinModes(){
  pinMode(EN12, OUTPUT);
  pinMode(a1, OUTPUT);
  pinMode(a2, OUTPUT);
  pinMode(EN34, OUTPUT);
  pinMode(a3, OUTPUT);
  pinMode(a4, OUTPUT);
}

void motorPinReset(){
  digitalWrite(a1, 0);
  digitalWrite(a2, 0);
  digitalWrite(a3, 0);
  digitalWrite(a4, 0);

  analogWrite(EN12, 0);
  analogWrite(EN34, 0);
}

void driveStop(){
  analogWrite(EN34, 0);
  analogWrite(EN12, 0);
}

void driveForward(int pwm){
  motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  digitalWrite(a1, 1);
  digitalWrite(a3, 1);
}

void driveBackward(int pwm){
  motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  digitalWrite(a2, 1);
  digitalWrite(a4, 1);
}

void driveSpin(int pwm, int dir){
  motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  digitalWrite(a2, dir);
  digitalWrite(a3, dir);
  digitalWrite(a1, !dir);
  digitalWrite(a4, !dir);
}