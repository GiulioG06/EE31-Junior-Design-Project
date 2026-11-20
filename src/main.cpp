#include "state.h"
#include "motor.h"
#include "collision_avoidance.h"
#include "color_sensing.h"
#include <Arduino.h>
#include "BatteryManagment.h"

String lane_color = "Yellow";

void setup(){
    // sets up serial connnection between for state machine and motor control
    Serial.begin(115200);
    // while (!Serial);
    motor_setup();
    setup_collision_avoidance();
    setup_color_sensing();
    batteryManagmentSetup();
}

void loop(){
    bool collision_detected = loop_collision_avoidance();

    String colors[NUM_SENSORS];
    loop_color_sensing(colors);

    // Serial.print("Sensor 1: ");
    // Serial.println(colors[0]);
    // Serial.print("Sensor 2: ");
    // Serial.println(colors[1]);

    if (collision_detected)
    {
        Serial.println("Collision detected!");
        driveStop();
    }
    int motor_speed = 0;

    // speed of correction should be slower for yellow bc it's a straight line
    if (lane_color == "Yellow")
    {
        motor_speed = 85;
    }
    else
    {
        motor_speed = 75;
    }

    if (colors[0] != lane_color) 
    {
        driveSpin(5, true);
            driveForward(motor_speed);
        Serial.println("turning left");
    }
    else if (colors[1] != lane_color)
    {
        driveSpin(5, false);
        driveForward(motor_speed);
        Serial.println("turning right");
    }
    else
    {
        driveForward(motor_speed);
        Serial.println("going forward");
    }

    readAndDisplayVoltage();

    delay(100);

}