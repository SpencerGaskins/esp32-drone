# ESP32 Micro Drone

A father/son project — 65mm brushed micro quadcopter built around two ESP32 WROOM-32 boards
communicating via ESP-NOW.

## Project Structure

```
esp32-controller/
├── firmware/
│   ├── flight-controller/    ← Flight controller ESP32 (IMU + PID + motors)
│   │   ├── platformio.ini
│   │   └── src/main.cpp
│   └── remote/               ← Remote controller ESP32 (joysticks + OLED)
│       ├── platformio.ini
│       └── src/main.cpp
├── docs/
│   ├── architecture.md       ← System design, pin assignments, data flow
│   └── bom.md                ← Full bill of materials
└── README.md
```

## Hardware

- 2x ESP32 WROOM-32
- 65mm brushed micro frame (VERBANA 6XS)
- 4x 716 coreless motors + props
- MPU-6050 IMU
- 4x IRLZ44N logic-level MOSFETs
- SSD1306 0.96" OLED display
- 2x KY-023 analog joysticks
- 1S LiPo batteries (JST 1.25mm)

## Getting Started

1. Install [PlatformIO IDE](https://platformio.org/install/ide?install=vscode) in VS Code
2. Open either `firmware/flight-controller` or `firmware/remote` as the workspace folder
3. Build and upload via PlatformIO

## Docs

- [Architecture & Pin Assignments](docs/architecture.md)
- [Bill of Materials](docs/bom.md)
