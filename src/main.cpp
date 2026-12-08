#include <Wire.h>
#include <Adafruit_MPU6050.h>
#include <Adafruit_Sensor.h>

// Function declarations
// void setup();
// void loop();

/*----------------------------------------------------------------
*                   MOTOR CONTROL FUNCTIONS
----------------------------------------------------------------*/
  // Calibration and angle tracking for gyroscope
void calibrateGyro();
void updateAngle();
// drive straight and turn function with gyroscope feedback
void driveStraight(unsigned long ms);
void turnToAngle(float angle);
void setMotors(int left, int right);
// digital write to motor pins directly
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
float currAngle = 0.0;
unsigned long lastTime = 0;

// --- Tuning Constants ---
constexpr float DEADBAND = 0.05;     // Ignore tiny noise (deg/s)
constexpr float KP_STRAIGHT = 5.0;   // Steering correction strength
constexpr float KP_TURN = 2.5;       // Turn deceleration strength
constexpr int BASE_SPEED = 160;      // Base PWM speed (0 - 255)

// ---I2c Pins ---
  constexpr int SDA_PIN = 8;
  constexpr int SCL_PIN = 9;

// defines for motor control pins
  // MOTOR 1
  constexpr int EN12 = 6;  // enable first motor
  constexpr int a1 = 4;  // forward driver
  constexpr int a2 = 5;  // backward driver

  // MOTOR 2
  constexpr int EN34 = 1;  // enable second motor
  constexpr int a3 = 42;     // forward driver
  constexpr int a4 = 2;     // backward driver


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

  delay(50); // Let electronics settle
  calibrateGyro();
  lastTime = micros();

  // --- Example Run ---
  // driveStraight(3000); // Drive straight for 3 seconds at 0 degrees
  // steerLeft(200, 100); // Steer left for a short duration
  // delay(2000);
  turnToAngle(180.0);  
  // turnToAngle(0.0);      // Turn 90 degrees
  driveStraight(3000);// Drive straight for 3 seconds along new heading
  turnToAngle(180.0);  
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
  currAngle += rateZ * dt;
}

// --- 3. Drive Straight Using Proportional Control ---
void driveStraight(unsigned long ms) {

  unsigned long startTime = millis();
  lastTime = micros();
  float initAngle = currAngle;

  while (millis() - startTime < ms) {
    updateAngle();
    float error = initAngle - currAngle;
    int correction = (int)(error * KP_STRAIGHT);

    // Adjust motor speeds to counter drift
    int leftSpeed = constrain(BASE_SPEED - correction, 0, 255);
    int rightSpeed = constrain(BASE_SPEED + correction, 0, 255);

    setMotors(leftSpeed, rightSpeed);
    delay(5);
  }
  stopMotors();
  Serial.println("Drive complete. Final angle: " + String(currAngle));
}

// --- 4. Turn Accurately to Target Angle ---
void turnToAngle(float angle) {
  lastTime = micros();

  float targetAngle = currAngle + angle;

  while (true) {
    updateAngle();
    float error = targetAngle - currAngle;

    // Stop once within 1.0 degree of target
    if (abs(error) < 0.5) break;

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
  Serial.println("Turn complete. Final angle: " + String(currAngle));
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
    digitalWrite(a2, 0);
    digitalWrite(a4, 0);
    digitalWrite(a1, 1);
    digitalWrite(a3, 1);
}

void steerRight(int pwm, int diff){
    analogWrite(EN12, pwm-diff);
    analogWrite(EN34, pwm);
    digitalWrite(a2, 0);
    digitalWrite(a4, 0);
    digitalWrite(a1, 1);
    digitalWrite(a3, 1);
}