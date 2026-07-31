/*
  Project: WaveRover - Hybrid Control Vehicle
  Module: Gesture Controller (Transmitter)
  Features: IR Array Analog Processing, Spatiotemporal Logic, ESP-NOW Broadcast
*/

#include <esp_now.h>
#include <WiFi.h>

// --- REPLACE WITH YOUR CAR'S MAC ADDRESS ---
uint8_t receiverAddress[] = {0xFF, 0xFF, 0xFF, 0xFF, 0xFF, 0xFF}; 

// --- IR SENSOR PINS ---
#define IR_SENSOR_1 34 // Front sensor
#define IR_SENSOR_4 35 // Back sensor

// --- THRESHOLDS & TIMING ---
const int IR_THRESHOLD = 100;      // Calibrated ADC threshold for hand reflection
const int GESTURE_TIMEOUT = 1000;  // Max ms allowed to complete a swipe

// --- ESP-NOW DATA STRUCTURE ---
typedef struct struct_message {
  char command[32];
} struct_message;
struct_message myData;
esp_now_peer_info_t peerInfo;

void setup() {
  Serial.begin(115200);
  
  pinMode(IR_SENSOR_1, INPUT);
  pinMode(IR_SENSOR_4, INPUT);

  // Initialize ESP-NOW
  WiFi.mode(WIFI_STA);
  if (esp_now_init() != ESP_OK) {
    Serial.println("Error initializing ESP-NOW");
    return;
  }

  // Register peer (The Car)
  memcpy(peerInfo.peer_addr, receiverAddress, 6);
  peerInfo.channel = 0;  
  peerInfo.encrypt = false;
  if (esp_now_add_peer(&peerInfo) != ESP_OK) {
    Serial.println("Failed to add peer");
    return;
  }
  
  Serial.println("CONTROLLER READY");
}

void sendCommand(const char* cmd) {
  strcpy(myData.command, cmd);
  esp_err_t result = esp_now_send(receiverAddress, (uint8_t *) &myData, sizeof(myData));
  if (result == ESP_OK) {
    Serial.print("Sent: "); Serial.println(cmd);
  } else {
    Serial.println("Error sending data");
  }
}

void loop() {
  int ir1_val = analogRead(IR_SENSOR_1);
  int ir4_val = analogRead(IR_SENSOR_4);

  // Check for Forward Swipe (Sensor 4 triggered, then Sensor 1)
  if (ir4_val > IR_THRESHOLD) {
    unsigned long startTime = millis();
    while (millis() - startTime < GESTURE_TIMEOUT) {
      if (analogRead(IR_SENSOR_1) > IR_THRESHOLD) {
        sendCommand("FORWARD");
        delay(1000); // Prevent double triggering
        sendCommand("STOP");
        return;
      }
    }
  }

  // Check for Backward Swipe (Sensor 1 triggered, then Sensor 4)
  if (ir1_val > IR_THRESHOLD) {
    unsigned long startTime = millis();
    while (millis() - startTime < GESTURE_TIMEOUT) {
      if (analogRead(IR_SENSOR_4) > IR_THRESHOLD) {
        sendCommand("BACKWARD");
        delay(1000); // Prevent double triggering
        sendCommand("STOP");
        return;
      }
    }
  }
  
  delay(50);
}
