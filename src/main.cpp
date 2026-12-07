#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// Function declarations
// void setup();
// void loop();
void calibrateGyro();
void updateAngle();
void driveStraight(unsigned long durationMs, float targetAngle);
void turnToAngle(float targetAngle);
void setMotors(int left, int right);
void stopMotors();
void motor_setup();
void configPinModes();
void motorPinReset();
void driveStop();
void driveForward(int pwm);
void driveBackward(int pwm);
void driveSpin(int pwm, bool dir);
void steerLeft(int pwm, int diff);
void steerRight(int pwm, int diff);

Adafruit_MPU6050 mpu;

// going to have to change gyroscope emasurement 
// bc its going ot be mounted on its side
// so the x or y axis will be the one that is used for turning 
// and going straight 

// --- Gyro & Angle Tracking ---
float gyroZ_offset = 0.0;
float currentAngle = 0.0;
unsigned long lastTime = 0;

// --- Tuning Constants ---
const float DEADBAND = 0.05;     // Ignore tiny noise (deg/s)
const float KP_STRAIGHT = 4.0;   // Steering correction strength
const float KP_TURN = 2.5;       // Turn deceleration strength
const int BASE_SPEED = 160;      // Base PWM speed (0 - 255)

// ---I2c Pins ---
  #define SDA_PIN 8
  #define SCL_PIN 9

// defines for motor control pins
  // MOTOR 1
  #define EN12 6  // enable first motor
  #define a1 4  // forward driver
  #define a2 5  // backward driver

  // MOTOR 2
  #define EN34 1  // enable second motor
  #define a3 42     // forward driver
  #define a4 2     // backward driver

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

void setup() {
  Serial.begin(115200);
  // while (!Serial);
  Serial.println("Serial connected");
  Wire.begin(SDA_PIN, SCL_PIN); 

  // setting up motor pins
  motor_setup();
  driveStop();
  Serial.println("Motor pins configured.");

  // Configure motor pins
  while(!mpu.begin()){
    Serial.println("Failed to find MPU6050!");
    delay(1000);
  }
  Serial.println("MPU6050 Found!");

  // Optimal settings for a ground robot
  mpu.setGyroRange(MPU6050_RANGE_250_DEG);
  mpu.setFilterBandwidth(MPU6050_BAND_21_HZ); // Filters out motor vibration

  delay(1000); // Let electronics settle
  calibrateGyro();
  lastTime = micros();

  // --- Example Run ---
  driveStraight(3000, 0.0); // Drive straight for 3 seconds at 0 degrees
  // turnToAngle(90.0);  
  // turnToAngle(0.0);      // Turn 90 degrees
  // driveStraight(3000, 90.0);// Drive straight for 3 seconds along new heading
  stopMotors();

  // driveForward(100);
}

void loop() {
  // Empty after running the sequence once
}

// --- 1. Calibrate Stationary Bias ---
void calibrateGyro() {
  Serial.println("Calibrating... Keep robot completely still.");
  float sum = 0.0;
  int samples = 1000;

  for (int i = 0; i < samples; i++) {
    sensors_event_t a, g, temp;
    mpu.getEvent(&a, &g, &temp);
    // Adafruit returns rad/s; convert to deg/s
    sum += g.gyro.z * 57.2957795;
    delay(2);
  }
  gyroZ_offset = sum / samples;
  Serial.print("Calibration complete. Offset: ");
  Serial.println(gyroZ_offset);
}

// --- 2. Update Current Yaw Angle ---
void updateAngle() {
  unsigned long now = micros();
  float dt = (now - lastTime) / 1000000.0;
  lastTime = now;

  sensors_event_t a, g, temp;
  mpu.getEvent(&a, &g, &temp);

  float rateZ = (g.gyro.z * 57.2957795) - gyroZ_offset;
  if (abs(rateZ) < DEADBAND) {
    rateZ = 0.0;
  }
  currentAngle += rateZ * dt;
}

// --- 3. Drive Straight Using Proportional Control ---
void driveStraight(unsigned long durationMs, float targetAngle) {
  unsigned long startTime = millis();
  lastTime = micros();

  while (millis() - startTime < durationMs) {
    updateAngle();
    float error = targetAngle - currentAngle;
    int correction = (int)(error * KP_STRAIGHT);

    // Adjust motor speeds to counter drift
    int leftSpeed = constrain(BASE_SPEED - correction, 0, 255);
    int rightSpeed = constrain(BASE_SPEED + correction, 0, 255);

    setMotors(leftSpeed, rightSpeed);
    delay(5);
  }
  stopMotors();
  Serial.println("Drive complete. Final angle: " + String(currentAngle));
}

// --- 4. Turn Accurately to Target Angle ---
void turnToAngle(float targetAngle) {
  lastTime = micros();

  while (true) {
    updateAngle();
    float error = targetAngle - currentAngle;

    // Stop once within 1.0 degree of target
    if (abs(error) < 1.0) break;

    // Slow down as the robot approaches the target angle
    int turnSpeed = (int)(abs(error) * KP_TURN);
    turnSpeed = constrain(turnSpeed, 85, 180); // 85 = minimum PWM to move motors

    if (error > 0) {
      setMotors(-turnSpeed, turnSpeed); // Pivot left
    } else {
      setMotors(turnSpeed, -turnSpeed); // Pivot right
    }
    delay(5);
  }
  Serial.println("Turn complete. Final angle: " + String(currentAngle));
  stopMotors();
  delay(200); // Brief pause to let chassis settle
}

// --- Motor Driver Helpers ---
void setMotors(int left, int right) {
  digitalWrite(a1, left >= 0 ? HIGH : LOW);
  digitalWrite(a2, left >= 0 ? LOW : HIGH);
  analogWrite(EN12, abs(left));

  digitalWrite(a3, right >= 0 ? HIGH : LOW);
  digitalWrite(a4, right >= 0 ? LOW : HIGH);
  analogWrite(EN34, abs(right));
}

void stopMotors() {
  setMotors(0, 0);
}


void motor_setup() {
  //Serial connection
  configPinModes();
}

/*Configuration of the GPIO modes*/
void configPinModes(){
  pinMode(EN12, OUTPUT);
  pinMode(a1, OUTPUT);
  pinMode(a2, OUTPUT);
  pinMode(EN34, OUTPUT);
  pinMode(a3, OUTPUT);
  pinMode(a4, OUTPUT);
}

void motorPinReset(){
  digitalWrite(a1, 0);
  digitalWrite(a2, 0);
  digitalWrite(a3, 0);
  digitalWrite(a4, 0);

  analogWrite(EN12, 0);
  analogWrite(EN34, 0);
  return;
}

void driveStop(){
  digitalWrite(a1, 0);
  digitalWrite(a2, 0);
  digitalWrite(a3, 0);
  digitalWrite(a4, 0);

  analogWrite(EN12, 0);
  analogWrite(EN34, 0);
  return;
}

void driveForward(int pwm){
  // motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  digitalWrite(a1, 0);
  digitalWrite(a3, 0);
  digitalWrite(a2, 1);
  digitalWrite(a4, 1);
  return;
}

void driveBackward(int pwm){
  // motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  digitalWrite(a2, 0);
  digitalWrite(a4, 0);
  digitalWrite(a1, 1);
  digitalWrite(a3, 1);
  return;
}

void driveSpin(int pwm, bool dir){
  // motorPinReset();
  analogWrite(EN34, pwm);
  analogWrite(EN12, pwm);
  digitalWrite(a2, dir);
  digitalWrite(a3, dir);
  digitalWrite(a1, !dir);
  digitalWrite(a4, !dir);
  return;
}

void steerLeft(int pwm, int diff){
    analogWrite(EN12, pwm);
    analogWrite(EN34, pwm-diff);
    digitalWrite(a1, 0);
    digitalWrite(a3, 0);
    digitalWrite(a2, 1);
    digitalWrite(a4, 1);
}

void steerRight(int pwm, int diff){
    analogWrite(EN12, pwm-diff);
    analogWrite(EN34, pwm);
    digitalWrite(a1, 0);
    digitalWrite(a3, 0);
    digitalWrite(a2, 1);
    digitalWrite(a4, 1);
}