#include <Arduino.h>

#define pin 4 // tester pin
#define pin2 5

// defines for motor control pins
  // MOTOR 1
  #define EN12 42  // enable first motor
  #define a1 43    // forward driver
  #define a2 44    // backward driver

  // MOTOR 2
  #define EN34 41  // enable second motor
  #define a3 1     // forward driver
  #define a4 2     // backward driver

// function declarations
void configPinModes();
void motorPinReset();
void driveForward();
void driveBackward();

void setup() {
  //Serial connection
  Serial.begin(115200);
  pinMode(pin, OUTPUT);
  digitalWrite(pin, 0);
  pinMode(pin2, OUTPUT);
  digitalWrite(pin2, 0);

  configPinModes();
}

void loop() {
  driveForward();

  for(int i = 0; i < 255; i++){
    analogWrite(pin, i);
    analogWrite(EN34, i);
    delay(100);
  }

  for(int i = 255; i > 0; i--){
    analogWrite(pin, i);
    analogWrite(EN34, i);
    delay(100);
  }

  // driveBackward();

  // for(int i = 0; i < 255; i++){
  //   analogWrite(pin2, i);
  //   analogWrite(EN34, i);
  //   delay(100);
  // }

  // for(int i = 255; i > 0; i--){
  //   analogWrite(pin2, i);
  //   analogWrite(EN34, i);
  //   delay(100);
  // }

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

  digitalWrite(EN12, 0);
  digitalWrite(EN34, 0);
}

// void setDirection(int n){
//   if(n == -1);
// }

void driveForward(){
  motorPinReset();
  digitalWrite(a1, 1);
  digitalWrite(a3, 1);
}

void driveBackward(){
  motorPinReset();
  digitalWrite(a2, 1);
  digitalWrite(a4, 1);
}

