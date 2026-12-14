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
#include "state.h"
#include "newMotor.h"
#include "Arduino.h"


// class laneFollowerHelper{

// };

// Read the color sensors, decide what color we're under, and control the 
// motors to either: drive straight if both sensors are under a color,
// and drive away from an edge if we detect black
void lane_following_loop(String lane_color) {
        //Decide if a wall is in front of the bot
    //bool collision_detected = loop_collision_avoidance();

    //Read color sensor background value + when each LED is on
    String colors[NUM_SENSORS];
    loop_color_sensing(colors);

    // if (collision_detected)
    // {
    //     Serial.println("Collision detected!");
    //     //driveStop();
    // }



    //If we don't detect a color on one side, turn towards that color
    if ((colors[0] != lane_color) && (colors[1] == lane_color) ) {
        steerLeft(90, 50);
        // steerLeft(75, 25);  // when5V into motors -- 125, 50
        //driveForward(150);
        Serial.println("turning left");
    } else if ((colors[1] != lane_color) && (colors[0] == lane_color)) {
        steerRight(90, 50);
        // steerRight(75, 25); // when5V into motors -- 125, 50
        //driveForward(150);
        Serial.println("turning right");
    } else if ((colors[0] == colors[1]) and lane_color) {
        driveForward(90);
        // driveForward(75); // when5V into motors -- 110
        Serial.println("going forward");
    }
    // else if ((colors[0] == colors[1]) && colors[0] == "Black"){
    //     // neither sensor detects color
    //     turnToAngle(15);
    // }
    else{
        //This is a stopgap fix. usually, when we lose the lane, we lose it 
        //turning to the right. so turn it back to the left if that happens.
        steerRight(110, 50);
    }
}