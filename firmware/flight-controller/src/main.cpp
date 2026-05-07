#include <Arduino.h>

// ── Flight Controller ─────────────────────────────────────────────
// ESP32 WROOM-32
// Receives throttle/pitch/roll/yaw from remote via ESP-NOW
// Reads MPU-6050 IMU → PID loop → drives 4x 716 brushed motors via IRLZ44N MOSFETs

void setup() {
    Serial.begin(115200);
    Serial.println("Flight Controller - Online");

    // TODO: Initialize ESP-NOW receiver
    // TODO: Initialize MPU-6050
    // TODO: Initialize motor PWM outputs
}

void loop() {
    // TODO: Receive control packet from remote
    // TODO: Read IMU
    // TODO: Run PID loop
    // TODO: Update motor outputs
}
