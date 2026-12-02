
#include "motorDriver.h"

void motor_setup() {
  //Serial connection should be in main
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

void driveStop(){
  // turn off everything
  digitalWrite(a1, 0);
  digitalWrite(a2, 0);
  digitalWrite(a3, 0);
  digitalWrite(a4, 0);

  analogWrite(EN12, 0);
  analogWrite(EN34, 0);
}

void driveForward(int pwm){
  // motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  // make sure the backwards pins are off
  digitalWrite(a1, 0);
  digitalWrite(a3, 0);
  // turn on the forward pins
  digitalWrite(a2, 1);
  digitalWrite(a4, 1);
}

void driveBackward(int pwm){
  // motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  // make sure the backwards pins are off
  digitalWrite(a2, 0);
  digitalWrite(a4, 0);
  // turn on the forward pins
  digitalWrite(a1, 1);
  digitalWrite(a3, 1);
}

void steerLeft(int pwm, int turn){
  analogWrite(EN12, pwm);
  analogWrite(EN34, pwm-turn);
  // make sure the backwards pins are off
  digitalWrite(a1, 0);
  digitalWrite(a3, 0);
  // turn on the forward pins
  digitalWrite(a2, 1);
  digitalWrite(a4, 1);
}

void steerRight(int pwm, int turn){
  analogWrite(EN12, pwm-turn);
  analogWrite(EN34, pwm);
  // make sure the backwards pins are off
  digitalWrite(a1, 0);
  digitalWrite(a3, 0);
  // turn on the forward pins
  digitalWrite(a2, 1);
  digitalWrite(a4, 1);
}

//not done
void turnLeft(int pwm, int angle){
  analogWrite(EN12, pwm);
  analogWrite(EN34, pwm);
  // make sure the backwards pins are off
  digitalWrite(a2, 0);
  digitalWrite(a3, 0);
  // turn on the forward pins
  digitalWrite(a1, 1);
  digitalWrite(a4, 1);
}

//not done
void turnRight(int pwm, int angle){
  analogWrite(EN12, pwm);
  analogWrite(EN34, pwm);
  // make sure the backwards pins are off
  digitalWrite(a1, 0);
  digitalWrite(a4, 0);
  // turn on the forward pins
  digitalWrite(a2, 1);
  digitalWrite(a3, 1);
}





