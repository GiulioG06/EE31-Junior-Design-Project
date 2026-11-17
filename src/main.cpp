#include <Arduino.h>
#include "BatteryManagment.h"

void setup() {
    Serial.begin(115200);
    batteryManagmentSetup();
}

void loop () {
    readAndDisplayVoltage();
    delay(1000);
}