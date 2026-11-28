// Arduino Blink 

#include <ESP32Servo.h>

#define INPUT_PIN_POTENTIOMETER 34
#define OUTPUT_PIN_SERVOMOTOR 26

Servo myServo;

void setup() {
  Serial.begin(9600);
  myServo.attach(OUTPUT_PIN_SERVOMOTOR);
}

void loop() {
  int analogValue = analogRead(INPUT_PIN_POTENTIOMETER);
  int angle = map(analogValue, 0, 4095, 0, 180);

  myServo.write(angle);

  Serial.print("Analog value: ");
  Serial.print(analogValue);
  Serial.print(" Angle value: ");
  Serial.println(angle);

  delay(100);

}