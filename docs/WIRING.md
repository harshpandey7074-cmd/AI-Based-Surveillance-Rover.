# Wiring and setup

## L298N to ESP32 (example pin map)
| L298N | ESP32 GPIO |
|---|---:|
| ENA | 25 |
| IN1 | 26 |
| IN2 | 27 |
| ENB | 14 |
| IN3 | 12 |
| IN4 | 13 |
| GND | GND |

Connect the left motor to OUT1/OUT2 and right motor to OUT3/OUT4. Follow your L298N board's jumper/PWM instructions. Use a suitable separate motor supply and connect grounds together. Never power motors from the ESP32 3.3 V output.

## ESP32-CAM
The sample firmware assumes the AI Thinker ESP32-CAM pin map. Use a stable 5 V supply with sufficient current. For common USB-to-serial programming, GPIO0 is pulled to GND during flashing; remove it and reset after upload.

## Network
Put the camera, controller and computer on the same Wi-Fi/LAN. Read the IP addresses from Serial Monitor. Verify the GPIO map and camera model for your exact hardware before connecting power. Test with wheels lifted.
