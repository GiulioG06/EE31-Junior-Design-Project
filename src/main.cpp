// #include "goBeyond.h"

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

#define SDA_PIN 8
#define SCL_PIN 9

void setup() {
    // instantaite SDA and SCL pins for I2C communication with MPU6050
    Wire.begin(SDA_PIN, SCL_PIN);
    Serial.begin(115200);
    while (!Serial);

    // check MPU6050 connection
    while(!mpu.begin()) {
        Serial.println("Failed to find MPU6050 chip");
        delay(1000);
    }
    Serial.println("MPU6050 Found!");

    // Use Low-Pass Filter to block motor/wheel vibrations; 
    // keep High-Pass disabled
    mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    mpu.setHighPassFilter(MPU6050_HIGHPASS_DISABLE);
    mpu.setGyroRange(MPU6050_RANGE_500_DEG);
}

void loop() {
    

    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);
    Serial.print(">Accel X: ");
    Serial.println(a.acceleration.x);
    Serial.print(">Accel Y: ");
    Serial.println(a.acceleration.y);
    Serial.print(">Accel Z: ");
    Serial.println(a.acceleration.z);
    Serial.print(">Gyro X: ");
    Serial.println(g.gyro.x);
    Serial.print(">Gyro Y: ");
    Serial.println(g.gyro.y);
    Serial.print(">Gyro Z: ");
    Serial.println(g.gyro.z);
    Serial.println(abs(g.gyro.x));
    Serial.println(abs(g.gyro.y));
    Serial.println(abs(g.gyro.z));


    if(abs(g.gyro.x) >= 0.05) Serial.println("Gyro X is greater than 0.05");
    if(abs(g.gyro.y) >= 0.05) Serial.println("Gyro Y is greater than 0.05");
    if(abs(g.gyro.z) >= 0.05) Serial.println("Gyro Z is greater than 0.05");

    Serial.println("________________________________");
    delay(100);

}


void detectDrift(){

}