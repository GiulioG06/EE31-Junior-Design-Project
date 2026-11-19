#include "state.h"
#include "motor.h"


void setup(){
    // sets up serial connnection between for state machine and motor control
    Serial.begin(115200);
    // while (!Serial);
    motor_setup();
    // state_setup();
    driveForward(150);
    pinMode(15, OUTPUT);

}

void loop(){
     digitalWrite(15, 1);
    // state_loop();
    Serial.println("driving");
    delay(1000);
    digitalWrite(15, 0);
    delay(1000);

    
}


