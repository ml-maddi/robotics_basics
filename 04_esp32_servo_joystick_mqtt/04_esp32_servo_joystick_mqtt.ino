#include <WiFi.h>
#include <PubSubClient.h>
#include <ESP32Servo.h>

#define JOYSTICK_VERTICAL_PIN   36  // VP
#define JOYSTICK_HORIZONTAL_PIN 39  // VN
#define SERVO_VERTICAL_PIN      25
#define SERVO_HORIZONTAL_PIN    13

const char* WIFI_SSID   = "Velxio-GUEST";
const char* WIFI_PASS   = "";
const char* MQTT_BROKER = "broker.emqx.io";
const int   MQTT_PORT   = 1883;

// Match the EXACT topics you entered in IoT MQTT Panel
const char* TOPIC_X     = "velxio/myrobot123/joystick_maddi_1_x";
const char* TOPIC_Y     = "velxio/myrobot123/joystick_maddi_1_y";

WiFiClient espClient;
PubSubClient mqtt(espClient);
Servo servoHorizontal;
Servo servoVertical;

int currentX = 90;
int currentY = 90;
int lastLocalX = 90;
int lastLocalY = 90;
bool remoteMode = false;

void onMqttMessage(char* topic, byte* payload, unsigned int length) {
  String msg = "";
  for (unsigned int i = 0; i < length; i++) {
    msg += (char)payload[i];
  }
  msg.trim();

  int angle = constrain(msg.toInt(), 0, 180);
  remoteMode = true;

  if (String(topic) == TOPIC_X) {
    currentX = angle;
    servoHorizontal.write(currentX);
    Serial.print("[PHONE X] ");
    Serial.println(currentX);
  } else if (String(topic) == TOPIC_Y) {
    currentY = angle;
    servoVertical.write(currentY);
    Serial.print("[PHONE Y] ");
    Serial.println(currentY);
  }
}

void connectMQTT() {
  while (!mqtt.connected()) {
    String clientId = "VelxioESP32-" + String(random(1000, 9999));
    Serial.print("Connecting to MQTT...");
    if (mqtt.connect(clientId.c_str())) {
      Serial.println(" CONNECTED!");
      mqtt.subscribe(TOPIC_X);
      mqtt.subscribe(TOPIC_Y);
      Serial.println("Subscribed to X and Y slider topics.");
    } else {
      Serial.print(" failed (rc=");
      Serial.print(mqtt.state());
      Serial.println("), retrying...");
      delay(2000);
    }
  }
}

void setup() {
  Serial.begin(115200);
  servoHorizontal.attach(SERVO_HORIZONTAL_PIN);
  servoVertical.attach(SERVO_VERTICAL_PIN);
  servoHorizontal.write(90);
  servoVertical.write(90);

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Serial.print("Connecting to Wi-Fi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(300);
    Serial.print(".");
  }
  Serial.println("\nWi-Fi Connected!");

  mqtt.setServer(MQTT_BROKER, MQTT_PORT);
  mqtt.setCallback(onMqttMessage);
  connectMQTT();
}

void loop() {
  if (!mqtt.connected()) {
    connectMQTT();
  }
  mqtt.loop();

  int localX = map(analogRead(JOYSTICK_HORIZONTAL_PIN), 0, 4095, 0, 180);
  int localY = map(analogRead(JOYSTICK_VERTICAL_PIN), 0, 4095, 0, 180);

  // Moving the virtual joystick takes control back from the phone
  if (abs(localX - lastLocalX) > 4 || abs(localY - lastLocalY) > 4) {
    remoteMode = false;
    lastLocalX = localX;
    lastLocalY = localY;
  }

  if (!remoteMode && (localX != currentX || localY != currentY)) {
    currentX = localX;
    currentY = localY;
    servoHorizontal.write(currentX);
    servoVertical.write(currentY);
    Serial.print("[VIRTUAL] X=");
    Serial.print(currentX);
    Serial.print("°, Y=");
    Serial.print(currentY);
    Serial.println("°");
  }

  delay(20);
}