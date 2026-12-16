/*
* collision_avoidance.cpp
* EE31 Junior Design Project
* 
* Implementations for functions in collision_avoidance.h
* Cleaned up on 12/10
*
* Authors: Brandon Douglas
*          Dorian Kodesch
*          Giulio Galloni
*          Owen Lawler
*/

#include "collision_avoidance.h"

// note: consider making this value and adcRead function shared between ir and
//       color sensors
const int NUM_SAMPLES_TO_AVG = 20;

// set up pins
void collision_avoidance_setup()
{
    Serial.println("settings up collision avoidance...");
    pinMode(IR_VOUT_PIN, INPUT); // Vout sensor input
    pinMode(IR_LED_PIN, OUTPUT); // IR LED
    pinMode(IR_INDICATOR_PIN, OUTPUT); // indicates when collision is detected

    // TODO: ensure that IR LED is turned off when necessary for partner demo
    //not doing collision avoidance now
    digitalWrite(IR_LED_PIN, 0);
    Serial.println("finsihed setting up collision avoidance!");
}

// read from IR sensor and make 
bool collision_avoidance_loop()
{
    // read from IR sensor
    int adcReading = read_ir_sensor();
    //Serial.print("IR Reading: ");
    //Serial.println(adcReading);

    // determine 
    bool collisionDetected = adcReading >= 1800; // we keep hiting blues clues so lowering this so help that
    digitalWrite(IR_INDICATOR_PIN, collisionDetected);
    return collisionDetected;
}

int read_ir_sensor() {
    int adcReadingSum = 0;
    // read the pin 20 times
    for (int i = 0; i < NUM_SAMPLES_TO_AVG; i++) {
        adcReadingSum += analogRead(IR_VOUT_PIN);
    }
    // calculate average reading and return
    return(adcReadingSum / NUM_SAMPLES_TO_AVG);
    
}