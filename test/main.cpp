// #include "goBeyond.h"

#include <Arduino.h>
#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

Adafruit_MPU6050 mpu;

#define SDA_PIN 8
#define SCL_PIN 9

#include <cmath>



class OrientationFilter {
private:
    float roll = 0.0f;
    float pitch = 0.0f;
    float yaw = 0.0f; 
    float alpha; // Filter weight (typically 0.96 to 0.98)
    bool initialized = false;

public:
    // alpha: closer to 1.0 trusts the gyro more (less noise, slower drift correction)
    OrientationFilter(float filterAlpha = 0.98f) : alpha(filterAlpha) {}

    // Inputs:
    // ax, ay, az: Accelerometer readings (in g's or m/s^2 - units cancel out)
    // gx, gy, gz: Gyroscope angular rates (in degrees/second, bias-subtracted)
    // dt: Time elapsed since last update (in seconds)
    void update(float ax, float ay, float az, float gx, float gy, float gz, float dt) {
        // 1. Calculate static roll yaw, and pitch from accelerometer (in degrees)
        const float radiansToDegrees = 57.2957795f;
        float accelRoll  = std::atan2(ay, az) * radiansToDegrees;
        float accelPitch = std::atan2(-ax, std::sqrt(ay * ay + az * az)) * radiansToDegrees;
        float accelYaw = std::atan2(az, ax) * radiansToDegrees; 

        // Initialize angle on first run so it doesn't slowly ramp up from 0
        if (!initialized) {
            roll = accelRoll;
            pitch = accelPitch;
            yaw = accelYaw;
            initialized = true;
            return;
        }

        // 2. Integrate gyroscope rates and blend with accelerometer (Complementary Filter)
        roll  = alpha * (roll  + gx * dt) + (1.0f - alpha) * accelRoll;
        pitch = alpha * (pitch + gy * dt) + (1.0f - alpha) * accelPitch;
        yaw = alpha * (yaw + gz * dt) + (1.0f - alpha) * accelYaw;
    }

    float getRoll() const { return roll; }
    float getPitch() const { return pitch; }
    float getYaw() const { return yaw; }
};

OrientationFilter filter(0.98f);
unsigned long lastTime = 0;

// Replace these with your stationary calibration offsets
const float GYRO_X_OFFSET = 0.0f;
const float GYRO_Y_OFFSET = 0.0f;
const float GYRO_Z_OFFSET = 0.0f;
constexpr float radsToDegrees = 57.2957795f;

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
    // mpu.setFilterBandwidth(MPU6050_BAND_21_HZ);
    // mpu.setHighPassFilter(MPU6050_HIGHPASS_DISABLE);
    // mpu.setGyroRange(MPU6050_RANGE_500_DEG);

    lastTime = micros();
}

void loop(){
    

    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);
    // Serial.print(">Accel X: ");
    // Serial.println(a.acceleration.x);
    // Serial.print(">Accel Y: ");
    // Serial.println(a.acceleration.y);
    // Serial.print(">Accel Z: ");
    // Serial.println(a.acceleration.z);
    Serial.print(">Gyro X: ");
    Serial.println(g.gyro.x);
    Serial.print(">Gyro Y: ");
    Serial.println(g.gyro.y);
    Serial.print(">Gyro Z: ");
    Serial.println(g.gyro.z);
    // Serial.println(abs(g.gyro.x));
    // Serial.println(abs(g.gyro.y));
    // Serial.println(abs(g.gyro.z));


    // if(abs(g.gyro.x) >= 0.05) Serial.println("Gyro X is greater than 0.05");
    // if(abs(g.gyro.y) >= 0.05) Serial.println("Gyro Y is greater than 0.05");
    // if(abs(g.gyro.z) >= 0.05) Serial.println("Gyro Z is greater than 0.05");

    Serial.println("________________________________");


    unsigned long now = micros();
    float dt = (now - lastTime) / 1000000.0f;
    lastTime = now;

    // 2. Read your sensor values (scaled to g's and deg/s)
    float ax = a.acceleration.x, ay = a.acceleration.y, az = a.acceleration.z; // Replace with actual accel reads
    float gx = g.gyro.x * radsToDegrees - GYRO_X_OFFSET;
    float gy = g.gyro.y * radsToDegrees - GYRO_Y_OFFSET;
    float gz = g.gyro.z * radsToDegrees - GYRO_Z_OFFSET;
    // 3. Update filter
    filter.update(ax, ay, az, gx, gy, gz, dt);

    Serial.print(">Roll: ");
    Serial.println(filter.getRoll());
    Serial.print(">Pitch: ");
    Serial.println(filter.getPitch());
    Serial.print(">Yaw: ");
    Serial.println(filter.getYaw());


    delay(5);
}




// setGyroRange

