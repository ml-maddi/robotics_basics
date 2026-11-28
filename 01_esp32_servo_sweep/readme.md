## Output & Demo

### Working Simulation

<!-- Replace the path below with your own recorded GIF or screenshot from Velxio -->
<p align="center">
  <img src="./assets/esp32-servo-sweep-demo.gif" alt="ESP32 Servo Motor Sweep Simulation on Velxio" width="650">
</p>

> _Simulated on [Velxio](https://velxio.dev/editor/) using an ESP32 DevKit V1 wired to a standard 180° hobby servo (`VIN → V+`, `GND → GND`, `D26 → PWM`)._

---

### Expected Behavior

When you compile and run the sketch, the ESP32 boots up, attaches a **50 Hz PWM** signal to **GPIO 26**, and drives the servo horn in a continuous back-and-forth sweep:

| Parameter                  | Expected Output                                                             |
| :------------------------- | :-------------------------------------------------------------------------- |
| **Sweep Range**            | `0°` → `180°` → `0°` (continuous loop)                                      |
| **Step Resolution**        | `1°` per step (`15 ms` delay between steps)                                 |
| **One-Way Duration**       | `~2.7 seconds` (`181 steps × 15 ms`)                                        |
| **Full Cycle Duration**    | `~5.4 seconds` (full sweep out and back)                                    |
| **PWM Signal (`GPIO 26`)** | `20 ms` period; pulse width smoothly varies from min (`0°`) to max (`180°`) |

#### What You Will See

1. **Servo Arm Motion:** The servo horn smoothly rotates clockwise from **0° to 180°**, then immediately reverses counterclockwise from **180° back to 0°**, repeating indefinitely.
2. **Serial Monitor:** Displays the standard ESP32 boot log (`rst:0x1 (POWERON_RESET)...`) confirming the emulated Xtensa chip started cleanly.
3. **Oscilloscope (Optional — Velxio):** Connecting Velxio's built-in **Oscilloscope** to pin `D26` displays a live square wave whose high-pulse width stretches wider as the servo approaches `180°` and narrows as it returns to `0°`.

---

### Quick Circuit Snapshot

![ESP32 Servo Wiring on Velxio](./assets/circuit-wiring.png)
