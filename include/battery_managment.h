/*
 * battery_management.h
 * EE31 Junior Design Project
 * 
 * Defines pins and functions needed for battery management
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

#ifndef BATTERYMANAGMENT_H
#define BATTERYMANAGMENT_H

#define BATTERY_PIN 7
#define LOW_BATTERY_PIN 48


void battery_managment_setup();
void read_and_display_voltage();

#endif 