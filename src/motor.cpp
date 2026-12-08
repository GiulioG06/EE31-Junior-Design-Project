#include "motor.h"


void motor_setup() {
  //Serial connection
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
  return;
}

void driveStop(){
  digitalWrite(a1, 0);
  digitalWrite(a2, 0);
  digitalWrite(a3, 0);
  digitalWrite(a4, 0);

  analogWrite(EN12, 0);
  analogWrite(EN34, 0);
  return;
}

void driveForward(int pwm){
  // motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  digitalWrite(a2, 1);
  digitalWrite(a4, 1);
  return;
}

void driveBackward(int pwm){
  // motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  digitalWrite(a1, 1);
  digitalWrite(a3, 1);
  return;
}

void driveSpin(int pwm, bool dir){
  // motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  digitalWrite(a2, dir);
  digitalWrite(a3, dir);
  digitalWrite(a1, !dir);
  digitalWrite(a4, !dir);
  return;
}

//true is left, false is right
//angle is in degrees
void spinAngle(bool dir, int angle){
  const int COUNT = 12000;
  int i = 0;
  Serial.println("eeeee here");
  if(angle == 90) {
    driveSpin(150, dir); 
    while(i < COUNT){
    Serial.println("in while loop");
     
     i++; 
    }
    driveStop();
  }
  else if(angle == 180) while(i < 2 * COUNT){ driveSpin(150, dir); i++; }
  else{
    Serial.println("down here");
    int start = millis();
    int end = angle * 100;
    while((millis() - start) < end) driveSpin(255, dir);
    driveStop();
  }
  
  Serial.println("end");
}

void steerLeft(int pwm, int diff){
    analogWrite(EN12, pwm);
    analogWrite(EN34, pwm-diff);
    digitalWrite(a2, 0);
    digitalWrite(a4, 0);
    digitalWrite(a1, 1);
    digitalWrite(a3, 1);
}

void steerRight(int pwm, int diff){
    analogWrite(EN12, pwm-diff);
    analogWrite(EN34, pwm);
    digitalWrite(a2, 0);
    digitalWrite(a4, 0);
    digitalWrite(a1, 1);
    digitalWrite(a3, 1);
}