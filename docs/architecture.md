# System Architecture

## Overview

Two ESP32 WROOM-32 boards communicate wirelessly via ESP-NOW.

```
[ REMOTE ]                         [ FLIGHT CONTROLLER ]
ESP32 WROOM-32                     ESP32 WROOM-32
  2x KY-023 joysticks                MPU-6050 IMU (I2C)
  SSD1306 OLED display               4x IRLZ44N MOSFETs
  1S LiPo                            4x 716 brushed motors
        |                            1S LiPo
        └──────── ESP-NOW ───────────┘
                  2.4GHz ~1ms latency
```

## Control Mapping

| Joystick        | Axis | Control   |
|-----------------|------|-----------|
| Left  joystick  | Y    | Throttle  |
| Left  joystick  | X    | Yaw       |
| Right joystick  | Y    | Pitch     |
| Right joystick  | X    | Roll      |

## ESP-NOW Packet

```cpp
typedef struct {
    uint16_t throttle;  // 0-1023
    int16_t  yaw;       // -512 to 512
    int16_t  pitch;     // -512 to 512
    int16_t  roll;      // -512 to 512
} ControlPacket;
```

## Motor Layout (top view)

```
  M1 (CCW) ── M2 (CW)
      \        /
       \      /
  M3 (CW) ── M4 (CCW)
```

## PID Loop (Flight Controller)

```
IMU → Error calculation → PID → Motor mix → PWM output
         ↑                              |
         └──────────────────────────────┘
                   feedback
```

## Pin Assignments

Board: **Seeed XIAO ESP32-C3**
All GPIO numbers refer to the ESP32-C3 internal GPIO, not the silk-screen label.

### Flight Controller (XIAO ESP32-C3)
| XIAO Label | GPIO | Function        | Notes                        |
|------------|------|-----------------|------------------------------|
| D4 / SDA   | IO6  | MPU-6050 SDA    | Hardware I2C                 |
| D5 / SCL   | IO7  | MPU-6050 SCL    | Hardware I2C                 |
| D0         | IO2  | Motor 1 PWM     | LEDC — boot strapping pin, keep low at boot |
| D1         | IO3  | Motor 2 PWM     | LEDC                         |
| D2         | IO4  | Motor 3 PWM     | LEDC                         |
| D3         | IO5  | Motor 4 PWM     | LEDC                         |

> ⚠️ IO2 must not be pulled LOW at boot or the chip won't start. The MOSFET gate
> should default low via a pull-down resistor on the gate, not on the ESP32 pin itself.

### Remote (XIAO ESP32-C3)
| XIAO Label | GPIO | Function          | Notes                  |
|------------|------|-------------------|------------------------|
| A0         | IO2  | Left joystick X   | ADC1 — throttle        |
| A1         | IO3  | Left joystick Y   | ADC1 — yaw             |
| A2         | IO4  | Right joystick X  | ADC1 — roll            |
| A3         | IO5  | Right joystick Y  | ADC1 — pitch           |
| D4 / SDA   | IO6  | OLED SDA          | Hardware I2C           |
| D5 / SCL   | IO7  | OLED SCL          | Hardware I2C           |

> ℹ️ All four joystick pins are on ADC1, which stays active when WiFi/ESP-NOW is running.
> ADC2 is unavailable when the radio is active on the C3.
