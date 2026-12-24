# 05 - ESP32 3D Line-Following Robot with Real-Time MQTT Control

An IoT-enabled 3-sensor line-following robot built and simulated in **Velxio** using an **ESP32 DevKit V1**, an **L293D Dual H-Bridge motor driver**, and **DFRobot Gravity Digital Line Tracking Sensors (SEN0017)**. The robot autonomously follows a black track in a 3D environment while streaming live sensor telemetry to an Android phone over **MQTT** and accepting real-time manual override commands (`LEFT`, `RIGHT`, `FORWARD`, `STOP`, `AUTO`).

---

## Demo

### 1. 3D World & Circuit Simulation (Velxio)

![3D World and Circuit Simulation](assets/workings1.gif)

### 2. Android Phone Real-Time MQTT Control & Telemetry

<img src="assets/workings2.gif" alt="Android MQTT Control and Live Sensor Data" width="320"/>

## Features

- **Autonomous 3-Sensor Line Following:** Uses Left, Center, and Right IR sensors with 2-stage steering (gentle arcs for slight drifts, tight turns for sharp corners, and forward-arc recovery if all sensors leave the line).
- **Real-Time Telemetry:** Publishes live sensor states (`L | C | R`) and active driving mode (`Mode`) every 500 ms over Wi-Fi/MQTT.
- **Manual Remote Override:** Seamlessly switch between `AUTO` line-following and manual steering (`LEFT`, `RIGHT`, `FORWARD`, `STOP`) from an Android phone.
- **Non-Blocking MQTT:** Reconnects to the MQTT broker in the background without freezing motor control or sensor reads.

---

## Components Used (Velxio Editor)

| Component                                           | Qty | Purpose                                                         |
| :-------------------------------------------------- | :-: | :-------------------------------------------------------------- |
| **ESP32 DevKit V1**                                 |  1  | Main microcontroller with built-in Wi-Fi for MQTT communication |
| **L293D Dual H-Bridge IC**                          |  1  | Drives both DC motors bidirectionally from separate motor power |
| **Gravity: Digital Line Tracking Sensor (SEN0017)** |  3  | Detects black line (`LOW`) vs. white floor (`HIGH`) at 3.3 V    |
| **DC Geared Motor**                                 |  2  | Left and Right differential-drive wheels                        |
| **9V Battery / Power Supply**                       |  1  | Dedicated motor power rail (`VCC2` on L293D)                    |

---

## Pinout & Wiring

### IR Line Sensors (Gravity SEN0017)

> All three sensors share `VCC` $\rightarrow$ **ESP32 `3V3`** and `GND` $\rightarrow$ **Common `GND`**.

| Sensor Position   | Sensor Pin    | ESP32 Pin |
| :---------------- | :------------ | :-------- |
| **Left Sensor**   | `OUT` (Pin 1) | `GPIO 34` |
| **Center Sensor** | `OUT` (Pin 1) | `GPIO 32` |
| **Right Sensor**  | `OUT` (Pin 1) | `GPIO 35` |

### L293D Motor Driver

> Connect **ESP32 `GND`**, **L293D `GND` (Pins 4, 5, 12, 13)**, **Sensor `GND`**, and **9V Battery `-`** together as a **Common Ground**. Tie `EN1` (Pin 1), `EN2` (Pin 9), and `VCC1` (Pin 16) to `3V3`/`5V`, and `VCC2` (Pin 8) to **9V `+`**.

| L293D Pin                     | Connection                      |
| :---------------------------- | :------------------------------ |
| `IN1` (Pin 2)                 | `GPIO 26` (Left Motor Forward)  |
| `IN2` (Pin 7)                 | `GPIO 27` (Left Motor Reverse)  |
| `IN3` (Pin 10)                | `GPIO 14` (Right Motor Forward) |
| `IN4` (Pin 15)                | `GPIO 12` (Right Motor Reverse) |
| `OUT1` & `OUT2` (Pins 3, 6)   | Left DC Motor (`+` & `-`)       |
| `OUT3` & `OUT4` (Pins 11, 14) | Right DC Motor (`+` & `-`)      |

---

## MQTT Configuration

- **Broker:** `broker.hivemq.com`
- **Port:** `1883` (TCP, no authentication)
- **Telemetry Topic (ESP32 $\rightarrow$ Phone):** `maddi/velxio_line_32/sensors`
- **Command Topic (Phone $\rightarrow$ ESP32):** `maddi/velxio_line_32/cmd`

### Supported Control Payloads

| Payload   | Action                                     |
| :-------- | :----------------------------------------- |
| `AUTO`    | Enables autonomous 3-sensor line following |
| `LEFT`    | Manual pivot left                          |
| `RIGHT`   | Manual pivot right                         |
| `FORWARD` | Manual drive straight                      |
| `STOP`    | Stops both motors                          |

---

## Project Structure

```text
05_esp32_line_robot_mqtt/
├── 05_esp32_line_robot_mqtt.ino   # Main ESP32 Arduino sketch (Line following + MQTT)
├── README.md                      # Project documentation
└── assets/
    ├── workings1.gif              # Velxio 3D world & circuit simulation recording
    └── workings2.gif              # Android IoT MQTT Panel screen recording
```

---

## How to Run

1. **Circuit & 3D World (Velxio):**
   - Open [Velxio Editor](https://velxio.dev/editor/) and wire the components according to the pinout table above.
   - Generate/load the 3D world (`world.html`) and ensure all 3 line sensors are bound in Left-to-Right order.
   - Paste `05_esp32_line_robot_mqtt.ino` into `sketch.ino` and start the simulation.
2. **Android Controller (IoT MQTT Panel):**
   - Install **IoT MQTT Panel** on Android and create a TCP connection to `broker.hivemq.com:1883`.
   - Add a **Text Log** panel subscribed to `maddi/velxio_line_32/sensors`.
   - Add **Button** panels publishing `AUTO`, `LEFT`, `RIGHT`, `FORWARD`, and `STOP` to `maddi/velxio_line_32/cmd`.
   - Make sure **`Disable dashboard prefix topic`** is checked on every panel so the topics match exactly.
