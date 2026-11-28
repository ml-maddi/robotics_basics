#include <ESP32Servo.h>          // Load the ESP32-compatible servo controller library

#define VRX_PIN     36           // ESP32 GPIO36 (VP / ADC1_0) reads joystick axis 1
#define VRY_PIN     39           // ESP32 GPIO39 (VN / ADC1_3) reads joystick axis 2
#define SERVO_X_PIN 13           // ESP32 GPIO13 sends PWM pulses to Servo 1
#define SERVO_Y_PIN 25           // ESP32 GPIO25 sends PWM pulses to Servo 2

Servo xServo;                    // Create a software "remote control" object for Servo 1
Servo yServo;                    // Create a software "remote control" object for Servo 2

void setup() {
  Serial.begin(9600);            // Open a text chat link to your screen at 9600 bits/sec
  xServo.attach(SERVO_X_PIN);    // Tell xServo to output PWM pulses on GPIO 13
  yServo.attach(SERVO_Y_PIN);    // Tell yServo to output PWM pulses on GPIO 25
}

void loop() {
  // 1. SENSE: Read raw 12-bit ADC numbers (0 to 4095) from both joystick axes
  int valueX = analogRead(VRX_PIN);
  int valueY = analogRead(VRY_PIN);

  // 2. THINK: Translate 0..4095 into 0..180 degrees
  int xAngle = map(valueX, 0, 4095, 0, 180);
  int yAngle = map(valueY, 0, 4095, 0, 180);

  // 3. ACT: Command both servos to move to those exact angles
  xServo.write(xAngle);
  yServo.write(yAngle);

  // Print live readings to the Serial Monitor so you can verify everything
  Serial.print("Joystick: ");
  Serial.print(valueX);
  Serial.print(", ");
  Serial.print(valueY);
  Serial.print(" => Servo Motor: ");
  Serial.print(xAngle);
  Serial.print("°, ");
  Serial.print(yAngle);
  Serial.println("°");

  delay(20);                     // Short 20 ms pause (matches one servo PWM frame & keeps simulation smooth)
}