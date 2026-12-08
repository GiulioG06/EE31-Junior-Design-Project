/*
 * collision_avoidance.h
 * EE31 Junior Design Project
 * 
 * Defines pins and functions needed for reading the collision avoidance sensor. 
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

#ifndef COLLISION_AVOIDANCE_H
#define COLLISION_AVOIDANCE_H

// #define IR_SENSOR_VIN_PIN 5
#define IR_SENSOR_VOUT_PIN 11
// #define IR_SENSOR_LED_PIN 4

#include <Arduino.h>

const int NUM_SAMPLES_TO_AVG = 20;

void setup_collision_avoidance();
bool loop_collision_avoidance();
int read_ir_sensor();

#endif