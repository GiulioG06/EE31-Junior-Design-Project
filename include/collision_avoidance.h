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

#define IR_VOUT_PIN 11
#define IR_LED_PIN 18
#define IR_INDICATOR_PIN 12

#include <Arduino.h>

void collision_avoidance_setup();
bool collision_avoidance_loop();
int read_ir_sensor();

#endif