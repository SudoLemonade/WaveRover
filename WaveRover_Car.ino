/*
  Project: WaveRover - Hybrid Control Vehicle
  Module: Car (Receiver)
  Features: ESP-NOW (Gestures), Bluetooth Serial (App), Ultrasonic Safety, Brownout Mitigation
*/

#include <esp_now.h>
#include <WiFi.h>
#include "BluetoothSerial.h"
#include "soc/soc.h"
#include "soc/rtc_cntl_reg.h"

// --- PIN CONFIGURATIONS ---
#define IN1 26
#define IN2 27
#define IN3 14
#define IN4 12
#define TRIG 13
#define ECHO 15 

// --- SYSTEM SETTINGS ---
const int SAFE_DISTANCE = 20; // Collision threshold in cm

// --- GLOBAL VARIABLES ---
BluetoothSerial SerialBT;
String currentAction = "STOP";
bool isGestureMode = true; // Defaults to Gesture control on boot

// --- ESP-NOW DATA STRUCTURE ---
typedef struct struct_message { 
  char command[32]; 
} struct_message;
struct_message myData;

// --- MOTOR CONTROL FUNCTIONS ---
void stop_car() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, LOW);
}
void move_forward() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}
void move_backward() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}
void turn_left() {
  digitalWrite(IN1, LOW); digitalWrite(IN2, HIGH);
  digitalWrite(IN3, HIGH); digitalWrite(IN4, LOW);
}
void turn_right() {
  digitalWrite(IN1, HIGH); digitalWrite(IN2, LOW);
  digitalWrite(IN3, LOW); digitalWrite(IN4, HIGH);
}

// --- ESP-NOW CALLBACK ---
void OnDataRecv(const esp_now_recv_info_t * info, const uint8_t *incomingData, int len) {
  if (isGestureMode) {
    memcpy(&myData, incomingData, sizeof(myData));
    String cmd = String(myData.command);
    
    if (cmd == "FORWARD") { currentAction = "FORWARD"; move_forward(); }
    else if (cmd == "BACKWARD") { currentAction = "BACKWARD"; move_backward(); }
    else { currentAction = "STOP"; stop_car(); }
  }
}

// --- ULTRASONIC SENSOR LOGIC ---
long get_distance() {
  digitalWrite(TRIG, LOW); delayMicroseconds(2);
  digitalWrite(TRIG, HIGH); delayMicroseconds(10);
  digitalWrite(TRIG, LOW);
  long duration = pulseIn(ECHO, HIGH);
  return duration * 0.0343 / 2;
}

void setup() {
  Serial.begin(115200);

  // Disable Brownout Detector to prevent reboots during high motor current draw
  WRITE_PERI_REG(RTC_CNTL_BROWN_OUT_REG, 0); 

  pinMode(IN1, OUTPUT); pinMode(IN2, OUTPUT);
  pinMode(IN3, OUTPUT); pinMode(IN4, OUTPUT);
  pinMode(TRIG, OUTPUT); pinMode(ECHO, INPUT);
  stop_car();

  // Initialize Bluetooth
  SerialBT.begin("WaveRover"); 
  
  // Initialize ESP-NOW
  WiFi.mode(WIFI_STA);
  if (esp_now_init() == ESP_OK) {
    esp_now_register_recv_cb(OnDataRecv);
  }
  
  Serial.println("CAR READY: Default Mode = GESTURE");
}

void loop() {
  // --- BLUETOOTH / APP CONTROL LOGIC ---
  if (SerialBT.available()) {
    char btCmd = SerialBT.read();
    
    // Mode Switch (X Key)
    if (btCmd == 'x' || btCmd == 'X') {
      isGestureMode = !isGestureMode;
      stop_car();
      if (isGestureMode) Serial.println("MODE: GESTURE");
      else Serial.println("MODE: APP (WASD)");
    }

    // Process WASD if in App Mode
    if (!isGestureMode) {
      if (btCmd == 'w' || btCmd == 'W') { currentAction = "FORWARD"; move_forward(); }
      else if (btCmd == 's' || btCmd == 'S') { currentAction = "BACKWARD"; move_backward(); }
      else if (btCmd == 'a' || btCmd == 'A') { currentAction = "LEFT"; turn_left(); }
      else if (btCmd == 'd' || btCmd == 'D') { currentAction = "RIGHT"; turn_right(); }
      else if (btCmd == ' ' || btCmd == 'q') { currentAction = "STOP"; stop_car(); }
    }
  }

  // --- AUTONOMOUS SAFETY LAYER ---
  if (currentAction == "FORWARD") {
    long dist = get_distance();
    if (dist > 0 && dist < SAFE_DISTANCE) {
      stop_car();
      currentAction = "STOP"; 
      Serial.println("Obstacle Detected. Hardware Override Triggered.");
    }
  }
  delay(20);
}
