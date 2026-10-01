#include <Arduino.h>

// #define pin 4 // tester pin
// #define pin2 5

// defines for motor control pins
  // MOTOR 1
  #define EN12 18  // enable first motor
  #define a1 3  // forward driver
  #define a2 8  // backward driver

  // MOTOR 2
  #define EN34 41  // enable second motor
  #define a3 42     // forward driver
  #define a4 2     // backward driver

// function declarations
void configPinModes();
void motorPinReset();
void driveBackward(int pwm);
void driveForward(int pwm);
void driveStop();
void driveSpin(int pwm);

void setup() {
  //Serial connection
  Serial.begin(115200);
  configPinModes();
}

void loop() {

  driveForward(150);
  delay(1000);

  // for(int i = 50; i < 255; i++){
  //   // analogWrite(pin, i);
  //   analogWrite(EN34, i);
  //   analogWrite(EN12, i);
  //   Serial.print(i);
  //   Serial.print("\n");
  //   delay(50);
  // }

  // for(int i = 255; i > 49; i--){
  //   // analogWrite(pin, i);
  //   analogWrite(EN34, i);
  //   analogWrite(EN12, i);
  //   delay(50);
  // }

  driveStop();
  delay(1000);
  driveBackward(150);
  delay(1000);

  // for(int i = 50; i < 255; i++){
  //   // analogWrite(pin2, i);
  //   analogWrite(EN34, i);
  //   analogWrite(EN12, i);
  //   delay(50);
  // }

  // for(int i = 255; i > 49; i--){
  //   // analogWrite(pin2, i);
  //   analogWrite(EN34, i);
  //   analogWrite(EN12, i);
  //   delay(50);
  // }

  driveStop();
  delay(1000);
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

void driveSpin(int pwm){
  motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  digitalWrite(a2, 1);
  digitalWrite(a3, 1);
}