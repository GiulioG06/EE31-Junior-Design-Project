/*
 * main.cpp
 * EE31 Junior Design Project
 * 
 * Top level code - currently runs the remotely commanded partner motions demo.
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

// #include "motor.h"
#include "lane_following.h"
#include "state.h"
#include "collision_avoidance.h"
#include "color_sensing.h"
#include <Arduino.h>
#include "battery_managment.h"
#include "newMotor.h"
//#include "websockets_config.h"


// Current lane color
String lane_color = "Yellow";

State state = {nullptr, -1, false, false, "Black"};
// State state = {state4, 4, false, false, "Black"};

// Blocking delay for main loop in milliseconds
#define LOOP_DELAY 25

//Setup before main loop runs
void setup() {
    // Sets up serial at 115200 baud for state machine and motor control
    Serial.begin(115200);
    // while (!Serial);

    // Setup each system or sensor
    collision_avoidance_setup();
    setup_color_sensing();
    battery_managment_setup();
    newMotor_setup();

   setup_websocket();
    setup_state(&state);

 

    // steerLeft(150, 40);
    // delay(3000);
    // steerRight(150, 75);
    // driveForward(150);
    // driveLeftMotor(150);
    // driveRightMotor(150);
    // delay(3000);
    // driveStop();
    
    // delay(3000);
    // driveStop();
}

//Loop function
void loop() {
    //Serial.println("Loopin------------------------------------");

    //Serial.print("CPU Freq (MHz): ");
    //Serial.println(ESP.getCpuFreqMHz());
    
    String colors[2];

    //Serial.println("curr color = " + state.currentColor);
    updateAngle();

    state.wallDetected = collision_avoidance_loop();
    loop_color_sensing(colors);

    if ((colors[0] == colors[1])); //  || (colors[0] != "Black") || (colors[1] != "Black")
    {
       state.currentColor = colors[0];
    }
    loop_state(&state);

    // lane_following_loop("Yellow");
    //Check if voltage from battery is below minimum levels
    read_and_display_voltage();
    //Delay so we don't loop too fast
    // delay(LOOP_DELAY);
}