# AI-Based Surveillance Rover

A Wi-Fi controlled surveillance rover combining ESP32 motor control, ESP32-CAM live video, and Python/OpenCV object detection using YOLOv3-Tiny.

## Features
- ESP32-CAM MJPEG video streaming over Wi-Fi
- ESP32 + L298N motor control: forward, backward, left, right, stop
- Real-time object detection and bounding boxes on a computer using YOLOv3-Tiny
- Separate camera and motor-controller modules

## Architecture
1. ESP32-CAM streams JPEG frames over the local network.
2. Python/OpenCV reads the stream and runs YOLOv3-Tiny inference on a computer.
3. ESP32 exposes an HTTP endpoint for movement commands.
4. L298N drives the rover's two DC motors.

## Repository structure
- `firmware/motor_controller/motor_controller.ino` — ESP32 motor controller
- `firmware/esp32_cam/esp32_cam.ino` — ESP32-CAM stream server (AI Thinker pinout)
- `python/rover_vision.py` — YOLOv3-Tiny detection
- `python/rover_control.py` — command-line movement control
- `python/requirements.txt` — Python dependencies
- `docs/WIRING.md` — example wiring notes

## Setup
### 1. Flash the motor controller
Edit Wi-Fi credentials and GPIO assignments in `firmware/motor_controller/motor_controller.ino`. Flash to ESP32 and note the IP printed in Serial Monitor (115200 baud).

### 2. Flash ESP32-CAM
Edit Wi-Fi credentials in `firmware/esp32_cam/esp32_cam.ino`. The sample uses the AI Thinker ESP32-CAM pin map. Flash it and note the stream URL printed in Serial Monitor, normally `http://CAMERA_IP:81/stream`.

### 3. Install Python packages
```bash
pip install -r python/requirements.txt
```

Download the YOLOv3-Tiny COCO model files and place them under `models/`:
- `yolov3-tiny.cfg`
- `yolov3-tiny.weights`
- `coco.names`

### 4. Run object detection
```bash
python python/rover_vision.py --stream http://CAMERA_IP:81/stream
```
Press `q` to close the video window.

### 5. Control movement
```bash
python python/rover_control.py --host ESP32_CONTROLLER_IP forward
python python/rover_control.py --host ESP32_CONTROLLER_IP stop
```
Supported commands: `forward`, `backward`, `left`, `right`, `stop`.

## Hardware notes
The GPIO mapping in the firmware is an example. Verify it against your exact ESP32 board and L298N module before wiring. Use a suitable separate motor supply; never power motors from the ESP32 3.3 V pin. All grounds must be common. Test with the wheels lifted first.

## Limitations
YOLOv3-Tiny inference runs on the connected computer, not on the ESP32. Detection speed depends on computer performance and Wi-Fi quality. This starter code does not provide autonomous navigation or obstacle avoidance.

## Tech stack
C/C++, Arduino IDE, ESP32, ESP32-CAM, Python, OpenCV, YOLOv3-Tiny, Wi-Fi, L298N.
