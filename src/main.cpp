/*
 * main.cpp
 * EE31 Junior Design Project
 * 
 * Top level code - currently runs the remotely commanded partner motions demo.
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

#include "state.h"
#include "motor.h"
#include "collision_avoidance.h"
#include "color_sensing.h"
#include <Arduino.h>
#include "BatteryManagment.h"

//Current lane color
String lane_color = "Yellow";

//Setup before main loop runs
void setup(){
    // Sets up serial connnection between for state machine and motor control
    Serial.begin(115200);
    // while (!Serial);

    //Setup functions for each system/sensor
    motor_setup();
    setup_collision_avoidance();
    setup_color_sensing();
    batteryManagmentSetup();
}

//Loop function
void loop(){
    //Decide if a wall is in front of the bot
    bool collision_detected = loop_collision_avoidance();

    //Read color sensor background value + when each LED is on
    String colors[NUM_SENSORS];
    loop_color_sensing(colors);

    if (collision_detected)
    {
        Serial.println("Collision detected!");
        driveStop();
    }
    int motor_speed = 0;

    //Correct for straight vs curved line in demo
    // speed of correction should be slower for yellow bc it's a straight line
    if (lane_color == "Yellow") {
        motor_speed = 85;
    } else {
        motor_speed = 75;
    }

    //Lane detection algorithm - if we don't detect a color on one side, turn
    //towards that color
    if (colors[0] != lane_color) {
        driveSpin(5, true);
            driveForward(motor_speed);
        Serial.println("turning left");
    } else if (colors[1] != lane_color) {
        driveSpin(5, false);
        driveForward(motor_speed);
        Serial.println("turning right");
    } else {
        driveForward(motor_speed);
        Serial.println("going forward");
    }

    //Check if voltage from battery is below minimum levels
    readAndDisplayVoltage();
    //Delay so we don't loop too fast
    delay(100);
}