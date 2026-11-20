#include <Arduino.h>

#include "BatteryManagment.h"


// constants for voltage dividor calculations
const float RESISTOR1 = 22000; // 22k ohm
const float RESISTOR2 = 10000; // 10k ohm
const float DIVIDER_RATIO = (RESISTOR1 + RESISTOR2) / RESISTOR2; // = 3.2
int voltageLimit = 5;

// set up input pin for DAC and output pin for low battery
void batteryManagmentSetup() {
  // Serial.begin(115200);
  pinMode(BATTERY_PIN, INPUT);
  pinMode(lowBatteryPin, OUTPUT);
}

// read the battery pin, serialprint voltage, and calculate if below 
// minimum voltage
void readAndDisplayVoltage() {

  // read and print voltage
  float sensorValue = analogRead(BATTERY_PIN);
  float rawVoltage = (sensorValue / 4095) * 3.3; 
  float batteryVoltage = (rawVoltage * DIVIDER_RATIO) + 0.5;
  Serial.print("Battery Voltage: ");
  Serial.print(batteryVoltage);
  Serial.println(" V");

  // calculate low battery warning
  bool batteryIndicator = false;
  if(batteryVoltage < voltageLimit) batteryIndicator = true;
  if(batteryIndicator) digitalWrite(lowBatteryPin, 1);
}