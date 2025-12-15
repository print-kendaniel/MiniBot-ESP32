/*
  MiniBot — Cloud Controlled Robot (ESP32 + Firebase)

  Controls DC motors using commands from Firebase Realtime Database.
  Commands are updated remotely and read by the ESP32 in real time.

  Author: Ken Daniel Llamanzares
*/

#include <WiFi.h>
#include <Firebase_ESP_Client.h>

// ---------------- WIFI CONFIG ----------------
#define WIFI_SSID "*****"
#define WIFI_PASSWORD "*******"

// ---------------- FIREBASE CONFIG ----------------
#define API_KEY "*********"
#define DATABASE_URL "**************/"

FirebaseData fbdo;
FirebaseAuth auth;
FirebaseConfig config;

// ---------------- MOTOR PINS ----------------
// Adjust based on your motor driver
#define IN1 26
#define IN2 27
#define IN3 14
#define IN4 12

// ---------------- FUNCTIONS ----------------
void stopMotors() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, LOW);
}

void moveForward() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void moveBackward() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

void turnLeft() {
  digitalWrite(IN1, LOW);
  digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH);
  digitalWrite(IN4, LOW);
}

void turnRight() {
  digitalWrite(IN1, HIGH);
  digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW);
  digitalWrite(IN4, HIGH);
}

// ---------------- SETUP ----------------
void setup() {
  Serial.begin(115200);

  pinMode(IN1, OUTPUT);
  pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT);
  pinMode(IN4, OUTPUT);

  stopMotors();

  // Connect WiFi
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Connecting to WiFi");
  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }
  Serial.println("\nConnected to WiFi");

  // Firebase config
  config.api_key = API_KEY;
  config.database_url = DATABASE_URL;

  Firebase.begin(&config, &auth);
  Firebase.reconnectWiFi(true);

  Serial.println("Firebase connected");
}

// ---------------- LOOP ----------------
void loop() {
  if (Firebase.RTDB.getInt(&fbdo, "/robot/command")) {
    int cmd = fbdo.intData();

    switch (cmd) {
      case 0: stopMotors(); break;
      case 1: moveForward(); break;
      case 2: moveBackward(); break;
      case 3: turnLeft(); break;
      case 4: turnRight(); break;
      default: stopMotors();
    }
  } else {
    Serial.println(fbdo.errorReason());
  }

  delay(150);
}
