
#include "motorDriver.h"

void setup(){

}

void loop(){
    
}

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
  digitalWrite(a2, 1);
  digitalWrite(a4, 1);
}



