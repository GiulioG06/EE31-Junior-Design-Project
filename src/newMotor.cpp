
#include "newMotor.h"
#include "state.h"
#include "collision_avoidance.h"

// Function declarations
// void setup();
// void loop();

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
constexpr float KP_STRAIGHT = 4.0;   // Steering correction strength
constexpr float KP_TURN = 2.0;       // Turn deceleration strength
constexpr int BASE_SPEED = 100;      // Base PWM speed (0 - 255)


void newMotor_setup() {
//   Serial.begin(115200);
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
  driveStop();

  // --- Example Run ---
  // driveStraight(3000); // Drive straight for 3 seconds at 0 degrees
  // steerLeft(200, 100); // Steer left for a short duration
  // delay(2000);
//   turnToAngle(180.0);  
//   // turnToAngle(0.0);      // Turn 90 degrees
//   driveStraight(3000);// Drive straight for 3 seconds along new heading
//   turnToAngle(180.0);  
//   stopMotors();

  // driveForward(100);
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
    delay(1);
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
void driveStraight(State *s) {
  static bool started = false;
  static float initAngle = 0.0f;

  updateAngle();

  s->wallDetected = loop_collision_avoidance();
  if (s->wallDetected) {
    stopMotors();
    // driveBackward(150);
    // delay(500);
    // stopMotors();
    started = false;
    return;
  }

  if (!started) {
    initAngle = currAngle;
    started = true;
  }

  float error = initAngle - currAngle;
  int correction = (int)(error * KP_STRAIGHT);

  int leftSpeed = constrain(BASE_SPEED - correction, BASE_SPEED - 50, BASE_SPEED + 50);
  int rightSpeed = constrain(BASE_SPEED + correction, BASE_SPEED - 50, BASE_SPEED + 50);

  setMotors(leftSpeed, rightSpeed);
  delay(25); // Small delay to avoid overwhelming the loop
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
    turnSpeed = constrain(turnSpeed, 100, 180); // 85 = minimum PWM to move motors

    if (error > 0) {
      setMotors(-turnSpeed, turnSpeed); // Pivot left
    } else {
      setMotors(turnSpeed, -turnSpeed); // Pivot right
    }
    delay(100);
  }
  Serial.println("Turn complete. Final angle: " + String(currAngle));
  stopMotors();
  delay(100); // Brief pause to let chassis settle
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
  digitalWrite(a2, 0);
  digitalWrite(a4, 0);
  digitalWrite(a1, 1);
  digitalWrite(a3, 1);
  return;
}

void driveBackward(int pwm){
  // motorPinReset();
  // analogWrite(EN34, pwm);
  // analogWrite(EN12, pwm);
  // digitalWrite(a2, 0);
  // digitalWrite(a4, 0);
  // digitalWrite(a1, 1);
  // digitalWrite(a3, 1);

  driveStop();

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
    // digitalWrite(a1, 0);
    // digitalWrite(a3, 0);
    // digitalWrite(a2, 1);
    // digitalWrite(a4, 1);
    digitalWrite(a2, 0);
    digitalWrite(a4, 0);
    digitalWrite(a1, 1);
    digitalWrite(a3, 1);
}

void steerRight(int pwm, int diff){
    analogWrite(EN12, pwm-diff);
    analogWrite(EN34, pwm);
    // digitalWrite(a1, 0);
    // digitalWrite(a3, 0);
    // digitalWrite(a2, 1);
    // digitalWrite(a4, 1);
    digitalWrite(a2, 0);
    digitalWrite(a4, 0);
    digitalWrite(a1, 1);
    digitalWrite(a3, 1);
    
}

//true is left, false is right
//angle is in degrees
void spinAngle(bool dir, int angle){
  const int COUNT = 12000;
  int i = 0;
  Serial.println("eeeee here");
  if(angle == 90) {
    driveSpin(150, dir); 
    while(i < COUNT){
    Serial.println("in while loop");
     
     i++; 
    }
    driveStop();
  }
  else if(angle == 180) while(i < 2 * COUNT){ driveSpin(150, dir); i++; }
  else{
    Serial.println("down here");
    int start = millis();
    int end = angle * 100;
    while((millis() - start) < end) driveSpin(255, dir);
    driveStop();
  }
  
  Serial.println("end");
}


void driveLeftMotor(int pwm){
  analogWrite(EN12, pwm);
  digitalWrite(a2, 0);
  digitalWrite(a1, 1);
}

void driveRightMotor(int pwm){
  analogWrite(EN34, pwm);
  digitalWrite(a4, 0);
  digitalWrite(a3, 1);
}