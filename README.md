# WaveRover: Non-Contact Gesture & App Controlled Robot

## Overview
The **WaveRover** is a dual-microcontroller robotic system designed to explore Non-Contact Human-Computer Interfaces (HCI). Built during my first semester of Computer Engineering at GIKI, this project allows a user to control a robotic vehicle entirely through touchless hand gestures, or seamlessly switch to a Bluetooth-enabled mobile app interface.

## Key Features
* **Decentralized Wireless Architecture:** Utilizes two ESP32 microcontrollers communicating via the peer-to-peer **ESP-NOW** protocol for sub-millisecond latency.
* **Spatiotemporal Gesture Recognition:** A custom linear IR sensor array uses analog signal processing and timing logic to translate hand swipes into directional vectors.
* **Hybrid Control Interface:** Integrates a Bluetooth Serial stack, allowing users to toggle between gesture control and a WASD-style digital interface via an Android app.
* **Autonomous Safety Layer:** An HC-SR04 ultrasonic sensor continuously calculates Time-of-Flight distances. If an obstacle breaches a 20cm threshold, a hardware interrupt halts the motor driver, overriding user input to prevent collisions.
* **Power Stability:** Includes programmatic Brownout Detector mitigation to stabilize the ESP32 during high-current DC motor spikes.

## Hardware Used
* 2x ESP32 Development Boards
* 1x L298N Dual H-Bridge Motor Driver
* 4x IR Emitter/Photodiode pairs (Custom Array)
* 1x HC-SR04 Ultrasonic Distance Sensor
* 4WD DC Motor Chassis
* 7.4V Li-ion Battery Pack

## File Structure
* `WaveRover_Car.ino`: The main receiver logic handling motors, ultrasonic interrupts, ESP-NOW receiving, and Bluetooth Serial processing.
* `WaveRover_Controller.ino`: The transmitter logic for analog IR sensor reading and gesture thresholding.

## Setup Instructions
1. Upload `WaveRover_Car.ino` to the vehicle ESP32. Ensure the partition scheme is set to **Huge APP (3MB No OTA)** to accommodate both Wi-Fi and Bluetooth stacks.
2. Obtain the MAC Address of the vehicle ESP32.
3. Insert the MAC Address into the `receiverAddress` array in `WaveRover_Controller.ino` and upload it to the controller ESP32.
4. (Optional) Connect using any standard Bluetooth Serial Terminal app on your phone to send WASD commands and toggle modes using the 'X' key.

## Author
**Mahir Azman Murad**
Computer Engineering, GIKI
