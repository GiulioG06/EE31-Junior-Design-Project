/*
 * lane_following.cpp
 * EE31 Junior Design Project
 * 
 * Implementations for functions in laneFollowing.h
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

#include "lane_following.h"
#include "color_sensing.h"
#include "collision_avoidance.h"
#include "motor.h"
#include "Arduino.h"

// Read the color sensors, decide what color we're under, and control the 
// motors to either: drive straight if both sensors are under a color,
// and drive away from an edge if we detect black
void lane_following_loop(String lane_color) {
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

    // Correct for straight vs curved line in demo
    // Speed of correction should be slower for yellow bc it's a straight line
    if (lane_color == "Yellow") {
        motor_speed = 85;
    } else {
        motor_speed = 75;
    }

    //If we don't detect a color on one side, turn towards that color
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
}