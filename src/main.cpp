#include "state.h"
#include "motor.h"


void setup(){
    // sets up serial connnection between for state machine and motor control
    Serial.begin(115200);
    // while (!Serial);
    motor_setup();
    state_setup();
    // driveForward(150);
}

void loop(){
    state_loop();
}


