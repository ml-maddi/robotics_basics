## ESP32 Potentiometer-Controlled Servo Motor (with Live Voltmeter)

This project demonstrates real-time analog-to-mechanical control using an **ESP32 DevKit V1**, a **rotary potentiometer**, a **hobby servo motor**, and a **DC voltmeter** simulated on [Velxio](https://velxio.dev/). Turning the potentiometer knob smoothly rotates the servo arm from `0°` to `180°` while displaying the live input voltage on the voltmeter and printing the raw ADC and mapped angle values to the Serial Monitor.

---

[ESP32 Servo Potentiometer Simulation](https://velxio.dev/ml-maddi-99/esp32servopotentiometer2/)

### How It Works

The circuit operates as a continuous closed-loop signal pipeline:

1. **Voltage Division (Potentiometer):** Wired between `3.3 V` and `GND`, the potentiometer acts as an adjustable voltage divider. Rotating the knob moves its internal wiper, outputting a continuous analog voltage between `0.00 V` and `3.30 V` on the `SIG` pin.
2. **Live Voltage Monitoring (DC Voltmeter):** Connected in parallel across `SIG` (`V+`) and `GND` (`V-`), the voltmeter measures the exact potential difference referenced to ground that is fed into the ESP32.
3. **Analog-to-Digital Conversion (ESP32 ADC):** `analogRead(34)` samples the incoming `0–3.3 V` signal on `GPIO 34` using the ESP32's **12-bit ADC**, converting it into an integer from `0` to `4095`.
4. **Range Mapping:** `map(analogValue, 0, 4095, 0, 180)` linearly scales the 12-bit ADC reading into a target servo angle between `0°` and `180°`.
5. **PWM Actuation (Servo Motor):** `myServo.write(angle)` uses an ESP32 hardware timer attached to `GPIO 26` (`ESP32Servo` library) to generate a `50 Hz` PWM signal (20 ms period). The pulse width (`~0.5 ms` to `2.5 ms`) commands the servo's internal closed-loop controller to move to and hold the target angle.

---

### Wiring Overview

| Component         | Pin   | ESP32 Pin / Net       | Notes                                                |
| :---------------- | :---- | :-------------------- | :--------------------------------------------------- |
| **Potentiometer** | `VCC` | `3V3`                 | Keeps analog input within ESP32's safe `3.3 V` limit |
| **Potentiometer** | `SIG` | `GPIO 34` (`D34`)     | 12-bit ADC input-only pin                            |
| **Potentiometer** | `GND` | `GND`                 | Common ground                                        |
| **DC Voltmeter**  | `V+`  | `SIG` (`GPIO 34` net) | Probes wiper output voltage                          |
| **DC Voltmeter**  | `V-`  | `GND`                 | Ground reference (`0 V`)                             |
| **Servo Motor**   | `V+`  | `VIN` (`5V`)          | Provides 5 V power for the motor                     |
| **Servo Motor**   | `PWM` | `GPIO 26` (`D26`)     | Hardware PWM control signal                          |
| **Servo Motor**   | `GND` | `GND`                 | Common ground                                        |

---

### Expected Output

- **DC Voltmeter:** Updates smoothly from `0.000 V` (full left) through `1.650 V` (center) to `3.300 V` (full right).
- **Servo Motor:** Rotates proportionally from `0°` to `180°` and holds its position steady when the knob stops moving.
- **Serial Monitor (`9600` baud):** Prints the live ADC reading and mapped angle every `100 ms`:

```text
Analog value: 0 Angle value: 0
Analog value: 1024 Angle value: 45
Analog value: 2048 Angle value: 90
Analog value: 2898 Angle value: 127
Analog value: 4095 Angle value: 180
```
