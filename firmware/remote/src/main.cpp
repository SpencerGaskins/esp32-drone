#include <Arduino.h>

// ── Remote Controller ─────────────────────────────────────────────
// ESP32 WROOM-32
// Reads 2x KY-023 joysticks → packs control struct → sends via ESP-NOW
// Displays status on SSD1306 OLED

// ── Pin Definitions ───────────────────────────────────────────────
#define JOY_LEFT_X    34    // Left joystick X  (throttle)
#define JOY_LEFT_Y    35    // Left joystick Y  (yaw)
#define JOY_RIGHT_X   32    // Right joystick X (roll)
#define JOY_RIGHT_Y   33    // Right joystick Y (pitch)

void setup() {
    Serial.begin(115200);
    Serial.println("Remote Controller - Online");

    // TODO: Initialize ESP-NOW transmitter
    // TODO: Initialize OLED display
    // TODO: Configure ADC pins
}

void loop() {
    // TODO: Read joystick values
    // TODO: Map to throttle/pitch/roll/yaw
    // TODO: Pack and send ESP-NOW packet
    // TODO: Update OLED display
}
