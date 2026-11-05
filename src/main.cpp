#include <Arduino.h>

#define BATTERY_PIN 1
#define lowBatteryPin 45
#define voltageLimit 5

const float RESISTOR1 = 22000; // 22k ohm
const float RESISTOR2 = 10000; // 10k ohm
const float DIVIDER_RATIO = (RESISTOR1 + RESISTOR2) / RESISTOR2; // = 3.2

void setup() {
  Serial.begin(115200);
  pinMode(BATTERY_PIN, INPUT);
  pinMode(lowBatteryPin, OUTPUT);
}

void loop() {
  bool batteryIndicator = false;

  float sensorValue = analogRead(BATTERY_PIN);
  float rawVoltage = (sensorValue / 4095) * 3.3; 
  float batteryVoltage = (rawVoltage * DIVIDER_RATIO) + 0.5;
  Serial.print("Battery Voltage: ");
  Serial.print(batteryVoltage);
  Serial.println(" V");
  if(batteryVoltage < voltageLimit) batteryIndicator = true;
  if(batteryIndicator) digitalWrite(lowBatteryPin, 1);

  delay(1000);
}