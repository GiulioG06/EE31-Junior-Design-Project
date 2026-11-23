#include "state.h"
#include "motor.h"


void setup(){
    // sets up serial connnection between for state machine and motor control
    Serial.begin(115200);
    // while (!Serial); // unod this when connected to usb
    motor_setup();
    state_setup();
}

void loop(){
    state_loop();
}


