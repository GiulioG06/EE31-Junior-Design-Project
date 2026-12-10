/*
 * battery_management.cpp
 * EE31 Junior Design Project
 * 
 * Implementations for functions in battery_management.h
 * Cleaned up on 12/1
 *
 * Authors: Brandon Douglas
 *          Dorian Kodesch
 *          Giulio Galloni
 *          Owen Lawler
 */

#include <Arduino.h>

#include "battery_managment.h"


// Constants for voltage dividor calculations
const float RESISTOR1 = 22000; // 22k ohm
const float RESISTOR2 = 10000; // 10k ohm
const float DIVIDER_RATIO = (RESISTOR1 + RESISTOR2) / RESISTOR2; // = 3.2
int voltageLimit = 6.0;

// Set up input pin for DAC and output pin for low battery
void battery_managment_setup() {
  // Serial.begin(115200);
  pinMode(BATTERY_PIN, INPUT);
  pinMode(LOW_BATTERY_PIN, OUTPUT);
}

// Read the battery pin, serialprint voltage, and calculate if below 
// minimum voltage
void read_and_display_voltage() {

  // Read and print voltage
  float sensorValue = analogRead(BATTERY_PIN);
  float rawVoltage = (sensorValue / 4095) * 3.3; 
  float batteryVoltage = (rawVoltage * DIVIDER_RATIO) + 0.5;
  Serial.print("Battery Voltage: ");
  Serial.print(batteryVoltage);
  Serial.println(" V");

  // Calculate low battery warning
  bool batteryIndicator = false;
  if(batteryVoltage < voltageLimit) batteryIndicator = true;
  if(batteryIndicator) digitalWrite(LOW_BATTERY_PIN, 1);
}