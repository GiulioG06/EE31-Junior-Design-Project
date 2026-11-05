#ifndef BATTERYMANAGMENT_H
#define BATTERYMANAGMENT_H

#define BATTERY_PIN 1
#define lowBatteryPin 45
#define voltageLimit 5


void batteryManagmentSetup();
void readAndDisplayVoltage();

#endif 