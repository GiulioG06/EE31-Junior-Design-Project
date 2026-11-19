#ifndef COLLISION_AVOIDANCE_H
#define COLLISION_AVOIDANCE_H

#define IR_SENSOR_VIN_PIN 5
#define IR_SENSOR_VOUT_PIN 6
#define IR_SENSOR_LED_PIN 4

#include <Arduino.h>

int last_sample_time = 0;
const int NUM_SAMPLES_TO_AVG = 20;

void setup_collision_avoidance();
bool loop_collision_avoidance();
int read_ir_sensor(int pin);

#endif