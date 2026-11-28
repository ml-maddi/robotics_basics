# ESP32 Dual-Axis Servo Control with Analog Joystick

A simulated robotics and embedded systems project built on **[Velxio](https://velxio.dev/)** that controls two servo motors (horizontal and vertical axes) in real time using a 2-axis analog joystick. Moving the thumbstick left/right rotates the horizontal servo (`0°–180°`), and moving it up/down rotates the vertical servo (`0°–180°`).

---

## Live Demo

![ESP32 Servo Joystick Demo](assets/working.gif)

[Live Simulation](https://velxio.dev/ml-maddi-99/esp32servojoystick1/)

---

## Project Structure

```text
03_esp32_servo_joystick/
├── assets/
│   └── working.gif                 # Live simulation demo recording
├── 03_esp32_servo_joystick.ino     # ESP32 Arduino sketch (12-bit ADC & PWM)
└── readme.md                       # Project documentation
```
