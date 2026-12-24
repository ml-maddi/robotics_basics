#include <WiFi.h>
#include <PubSubClient.h>

// 1. Wi-Fi & MQTT Settings (Velxio simulated Wi-Fi)
const char* ssid        = "Wokwi-GUEST";
const char* password    = "";
const char* mqtt_server = "broker.hivemq.com";

const char* TOPIC_SENSORS = "maddi/velxio_line_32/sensors";
const char* TOPIC_CMD     = "maddi/velxio_line_32/cmd";

// 2. Pin Definitions
// Gravity SEN0017 IR Sensors (LOW = Black Line, HIGH = White Floor)
const int LEFT_SENSOR   = 34;
const int CENTER_SENSOR = 32;
const int RIGHT_SENSOR  = 35;

// L293D Motor Driver Pins
const int L_IN1 = 26;
const int L_IN2 = 27;
const int R_IN3 = 14;
const int R_IN4 = 12;

// 3. Speed Tuning (0 - 255)
// 3. Speed Tuning (0 - 255) — Slower & smoother for tight curves
const int DRIVE_SPEED       = 95;  // Steady straight speed
const int GENTLE_OUTER      = 115; // Slight drift: outer wheel
const int GENTLE_INNER      = 55;  // Slight drift: inner wheel
const int SHARP_OUTER       = 125; // Sharp corner: outer wheel
const int SHARP_INNER       = 0;   // Sharp corner: inner wheel stopped (no reverse)
const int RECOVER_OUTER     = 110; // Wider forward arc if all 3 sensors hit white
const int RECOVER_INNER     = 30;
const int MANUAL_TURN_SPEED = 140; // Speed for phone LEFT/RIGHT buttons

// --- Motor Helper Functions ---

WiFiClient espClient;
PubSubClient client(espClient);

String currentMode = "AUTO";     // Modes: AUTO, LEFT, RIGHT, FORWARD, STOP
String lastTurn    = "STRAIGHT"; // Remembers last line direction if overshot
unsigned long lastSendTime = 0;
unsigned long lastMqttTry  = 0;

// --- Motor Helper Functions ---

// --- Motor Helper Functions ---
void setMotors(int leftFwd, int leftRev, int rightFwd, int rightRev) {
  analogWrite(L_IN1, leftFwd);
  analogWrite(L_IN2, leftRev);
  analogWrite(R_IN3, rightFwd);
  analogWrite(R_IN4, rightRev);
}

void moveForward()  { setMotors(DRIVE_SPEED, 0, DRIVE_SPEED, 0); }
void gentleLeft()   { setMotors(GENTLE_INNER, 0, GENTLE_OUTER, 0); }
void gentleRight()  { setMotors(GENTLE_OUTER, 0, GENTLE_INNER, 0); }
void sharpLeft()    { setMotors(SHARP_INNER, 0, SHARP_OUTER, 0); }
void sharpRight()   { setMotors(SHARP_OUTER, 0, SHARP_INNER, 0); }
void recoverLeft()  { setMotors(RECOVER_INNER, 0, RECOVER_OUTER, 0); }
void recoverRight() { setMotors(RECOVER_OUTER, 0, RECOVER_INNER, 0); }
void manualLeft()   { setMotors(0, MANUAL_TURN_SPEED, MANUAL_TURN_SPEED, 0); }
void manualRight()  { setMotors(MANUAL_TURN_SPEED, 0, 0, MANUAL_TURN_SPEED); }
void stopMotors()   { setMotors(0, 0, 0, 0); }



// --- Runs automatically when Android phone sends a command ---
void callback(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  msg.trim();
  msg.toUpperCase();
  currentMode = msg; // Accepts: AUTO, LEFT, RIGHT, FORWARD, STOP
  Serial.println("Phone Command Received: " + currentMode);
}

// --- Non-blocking MQTT reconnect (never freezes the robot) ---
void tryMqttReconnect() {
  if (client.connected()) return;
  if (millis() - lastMqttTry < 5000) return; // Retry every 5 seconds
  lastMqttTry = millis();

  Serial.print("Connecting to MQTT... ");
  String clientId = "VelxioBot-" + String(random(0xffff), HEX);
  if (client.connect(clientId.c_str())) {
    Serial.println("Connected!");
    client.subscribe(TOPIC_CMD);
  } else {
    Serial.print("Failed, rc=");
    Serial.println(client.state());
  }
}

void setup() {
  Serial.begin(115200);

  pinMode(LEFT_SENSOR, INPUT);
  pinMode(CENTER_SENSOR, INPUT);
  pinMode(RIGHT_SENSOR, INPUT);

  pinMode(L_IN1, OUTPUT);
  pinMode(L_IN2, OUTPUT);
  pinMode(R_IN3, OUTPUT);
  pinMode(R_IN4, OUTPUT);
  stopMotors();

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWiFi Connected!");

  client.setServer(mqtt_server, 1883);
  client.setCallback(callback);
}

void loop() {
  tryMqttReconnect();
  if (client.connected()) {
    client.loop();
  }

  // Read all 3 Gravity SEN0017 sensors (LOW = Black Line, HIGH = White Floor)
  int leftVal   = digitalRead(LEFT_SENSOR);
  int centerVal = digitalRead(CENTER_SENSOR);
  int rightVal  = digitalRead(RIGHT_SENSOR);

  // Movement Logic: Manual Phone Override OR 3-Sensor Auto Line Following
  if (currentMode == "LEFT") {
    manualLeft();
  } else if (currentMode == "RIGHT") {
    manualRight();
  } else if (currentMode == "FORWARD") {
    moveForward();
  } else if (currentMode == "STOP") {
    stopMotors();
  } else {
    // AUTO 3-Sensor Line-Follower Logic
    if (leftVal == HIGH && centerVal == LOW && rightVal == HIGH) {
      // Perfectly centered on the black line
      moveForward();
      lastTurn = "STRAIGHT";
    } else if (leftVal == LOW && centerVal == LOW && rightVal == HIGH) {
      // Slight drift right -> gentle left arc
      gentleLeft();
      lastTurn = "LEFT";
    } else if (leftVal == LOW && centerVal == HIGH && rightVal == HIGH) {
      // Sharp left corner -> tight left turn
      sharpLeft();
      lastTurn = "LEFT";
    } else if (leftVal == HIGH && centerVal == LOW && rightVal == LOW) {
      // Slight drift left -> gentle right arc
      gentleRight();
      lastTurn = "RIGHT";
    } else if (leftVal == HIGH && centerVal == HIGH && rightVal == LOW) {
      // Sharp right corner -> tight right turn
      sharpRight();
      lastTurn = "RIGHT";
    } else if (leftVal == LOW && centerVal == LOW && rightVal == LOW) {
      // All three on black (crossing/start) -> keep moving forward
      moveForward();
    } else {
      // All three on white (overshot curve) -> recover toward last seen line
     if (lastTurn == "LEFT")       recoverLeft();
      else if (lastTurn == "RIGHT") recoverRight();
      else                          moveForward();
    }
  }

  // Print to Serial Monitor AND publish to Android phone every 500 ms
  if (millis() - lastSendTime > 500) {
    lastSendTime = millis();
    String data = "L:" + String(leftVal) +
                  " | C:" + String(centerVal) +
                  " | R:" + String(rightVal) +
                  " | Mode:" + currentMode;
    Serial.println(data);
    if (client.connected()) {
      client.publish(TOPIC_SENSORS, data.c_str());
    }
  }
}