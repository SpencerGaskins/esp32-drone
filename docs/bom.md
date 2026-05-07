# Bill of Materials

## Hardware

| # | Part | Spec | Qty | Source |
|---|------|------|-----|--------|
| 1 | ESP32 WROOM-32 DevKit | On hand | 2 | — |
| 2 | VERBANA 6XS Frame | 65mm brushed | 1 | Amazon |
| 3 | Coliao 716 Coreless Motor | 3.7V, 19000KV, CW+CCW | 2 sets | Amazon |
| 4 | 55mm Props | CW + CCW, included with motors | 4 | Amazon |
| 5 | HiLetgo MPU-6050 GY-521 | I2C, 6DOF | 1 (3-pack) | Amazon |
| 6 | HiLetgo SSD1306 OLED | 0.96", 128x64, I2C, 4-pin | 1 | Amazon |
| 7 | MTDELE KY-023 Joystick | Dual-axis analog | 2 | Amazon |
| 8 | ALLECIN IRLZ44N MOSFET | Logic-level, TO-220, 47A/55V | 4 | Amazon |
| 9 | 1N4001 Flyback Diode | Motor back-EMF protection | 4 | On hand |
| 10 | 100nF Ceramic Cap | Motor driver decoupling | 4 | On hand |
| 11 | 1S LiPo 500-800mAh | JST 1.25mm | 2 | On hand |
| 12 | Perfboard | Flight controller circuit | 1 | On hand |

## Wiring Notes

- Motor supply voltage: 3.7V (1S LiPo direct)
- Logic supply: 3.3V from ESP32 onboard regulator
- MOSFET gate driven directly from ESP32 GPIO (3.3V logic-level)
- MPU-6050 and OLED both on I2C bus (SDA=21, SCL=22)
- Add 100nF cap across each motor's power leads to suppress noise
- Add flyback diode across each motor (cathode to +, anode to -)
