#include <Arduino.h>

// ============================================================
// ESP32-C3 Quadcopter Motor Controller
// Motors: 716 coreless brushed motors via MOSFETs
// ============================================================

// --- Motor GPIO pins ---
#define MOTOR_FL  2   // Front Left
#define MOTOR_FR  3   // Front Right
#define MOTOR_RL  4   // Rear Left
#define MOTOR_RR  5   // Rear Right

// --- PWM settings ---
#define PWM_FREQ  20000   // 20kHz (above hearing range)
#define PWM_RES   8       // 8-bit resolution (0-255)
#define PWM_MIN   0       // Motor off
#define PWM_MAX   255     // Full throttle

// ============================================================
// Set individual motor speed (0-255)
// ============================================================
void setMotor(int pin, int speed) {
  speed = constrain(speed, PWM_MIN, PWM_MAX);
  ledcWrite(pin, speed);
}

// ============================================================
// Set all motors to the same speed
// ============================================================
void setAllMotors(int speed) {
  setMotor(MOTOR_FL, speed);
  setMotor(MOTOR_FR, speed);
  setMotor(MOTOR_RL, speed);
  setMotor(MOTOR_RR, speed);
}

// ============================================================
// Arm motors
// ============================================================
void armMotors() {
  Serial.println("Arming motors...");
  setAllMotors(PWM_MIN);
  delay(2000);
  Serial.println("Motors armed.");
}

// ============================================================
// Setup
// ============================================================
void setup() {
  Serial.begin(115200);
  delay(1000);
  Serial.println("ESP32-C3 Drone Motor Controller");
  Serial.println("================================");

  // New API in Arduino ESP32 core 3.x - ledcAttach handles everything
  ledcAttach(MOTOR_FL, PWM_FREQ, PWM_RES);
  ledcAttach(MOTOR_FR, PWM_FREQ, PWM_RES);
  ledcAttach(MOTOR_RL, PWM_FREQ, PWM_RES);
  ledcAttach(MOTOR_RR, PWM_FREQ, PWM_RES);

  // Arm all motors
  armMotors();

  Serial.println("Ready. Sending test sequence...");
}

// ============================================================
// Loop - ramp up to 30% then back down
// Replace with flight controller logic later
// ============================================================
void loop() {
  Serial.println("Ramping up to 30%...");
  for (int speed = PWM_MIN; speed <= 76; speed++) {
    setAllMotors(speed);
    delay(20);
  }
  delay(2000);

  Serial.println("Ramping down...");
  for (int speed = 76; speed >= PWM_MIN; speed--) {
    setAllMotors(speed);
    delay(20);
  }
  delay(3000);
}
