# MiniBot — Cloud Controlled Robot (ESP32 + Firebase)

MiniBot is a cloud-controlled robotic system that uses an ESP32 microcontroller and Firebase Realtime Database to enable remote robot movement over the internet.

## Project Overview
The robot continuously listens for control commands stored in Firebase and executes motor actions in real time. This eliminates the distance limitations of Bluetooth-based robots and demonstrates practical IoT control using cloud infrastructure.

## Features
- Cloud-based robot control via Firebase Realtime Database
- Real-time command updates
- ESP32 WiFi connectivity
- Simple and expandable motor control logic

## Hardware Components
- ESP32
- DC motors
- Motor driver (L298N or L293D)
- Battery pack

## Technologies Used
- ESP32 (Arduino framework)
- Firebase Realtime Database
- WiFi communication

## Firebase Command Structure
Path:
