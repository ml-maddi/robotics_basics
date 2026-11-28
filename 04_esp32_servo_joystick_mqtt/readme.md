# ESP32 Dual-Axis Servo Control (Virtual Joystick + Android MQTT Remote)

A simulated IoT and robotics project built on **[Velxio](https://velxio.dev/)** that controls two servo motors (horizontal and vertical axes) using **two simultaneous control methods**:

1. **Local Control:** A virtual 2-axis analog joystick inside the Velxio circuit simulator.
2. **Remote Control:** A real Android smartphone sending live angle commands (`0°–180°`) over **MQTT** via the **IoT MQTT Panel** app.

Moving either controller automatically hands over control without the two inputs fighting each other.

---

## Live Demo

![ESP32 Servo Joystick MQTT Demo](assets/working.gif)

> **Try it on Velxio:** `[Live Simulation](https://velxio.dev/ml-maddi-99/esp32servojoystick/)`

---

## Project Structure

```text
04_esp32_servo_joystick_mqtt/
├── assets/
│   └── working.gif                     # Side-by-side demo (Velxio + Android phone via scrcpy)
├── 04_esp32_servo_joystick_mqtt.ino    # ESP32 Arduino sketch (Wi-Fi, MQTT, ADC, PWM)
└── readme.md                           # Project documentation
```
