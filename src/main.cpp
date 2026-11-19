#include "state.h"
#include "motor.h"
#include "color_sensing.h"

String lane_color = "Yellow";

void setup(){
    // sets up serial connnection between for state machine and motor control
    Serial.begin(115200);
    // while (!Serial);
    motor_setup();
    setup_color_sensing();
    // state_setup();
    //driveForward(150);
    //pinMode(15, OUTPUT);

}

void loop(){
    String colors[NUM_SENSORS];
    loop_color_sensing(colors);
    Serial.print("Sensor 1: ");
    Serial.println(colors[0]);
    Serial.print("Sensor 2: ");
    Serial.println(colors[1]);

<<<<<<< HEAD
    if (colors[0] != lane_color)
    {
        driveSpin(100, true);
    }
    else if (colors[1] != lane_color)
    {
        driveSpin(100, false);
    }
    else
    {
        driveForward(85);
    }

    driveForward(85);
    //digitalWrite(15, 1);
    // state_loop();
    //Serial.println("driving");
    //delay(1000);
    //digitalWrite(15, 0);
    //delay(1000);
}


=======
    
}
>>>>>>> 26d760bec5b494913fedf287adb31e95c2fe65ce
