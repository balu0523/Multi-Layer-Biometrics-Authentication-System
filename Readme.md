# 🔐 Multi-Fingerprint Sequence Based Door Lock System (Arduino)

## 📌 Project Overview
This project implements a high-security door lock system using an Adafruit fingerprint sensor and Arduino, where access is granted only if a user provides 4 fingerprints in the exact same order in which they were registered. Unlike traditional fingerprint locks that unlock with a single finger, this system works like a biometric passcode, where each fingerprint acts as a digit, the sequence and order matter, and the lock opens only after all 4 fingerprints match correctly.

## 🎯 Key Features
- Register 4 fingerprints in a specific order
- Store the fingerprint sequence as one access set
- During verification, user must provide all 4 fingerprints
- Order-sensitive authentication (wrong order = access denied)
- Controls a relay module to open/close a lock
- Uses Adafruit Fingerprint Sensor library

## 🧠 How the System Works

### Registration Phase
The user places 4 fingers one by one on the fingerprint sensor. Each fingerprint’s ID is stored in an array in the exact order of placement. This ordered sequence becomes the authorized fingerprint set.

Example:
Registered Order:
Finger 1 → ID 3  
Finger 2 → ID 7  
Finger 3 → ID 1  
Finger 4 → ID 9  

### Authentication Phase
The user again places 4 fingerprints. The system waits until all 4 fingerprints are scanned and then compares them one-by-one with the registered sequence. If all fingerprints match in the same order, the lock opens. If any fingerprint is wrong or the order is incorrect, access is denied.

## 🧩 Hardware Requirements
- Arduino Uno / Nano / Mega
- Adafruit Optical Fingerprint Sensor
- Relay Module
- Solenoid Lock / Door Lock
- Jumper Wires
- External power supply (for lock if required)

## 🔌 Pin Connections

| Component        | Arduino Pin |
|------------------|-------------|
| Fingerprint TX   | Pin 2       |
| Fingerprint RX   | Pin 3       |
| Relay IN         | Pin 4       |
| VCC / GND        | As required |

Note: Relay is assumed to be ACTIVE LOW.

## 📦 Software Requirements
- Arduino IDE
- Adafruit Fingerprint Sensor Library
- SoftwareSerial Library (built-in)

## 🧪 Code Behavior Summary

### Constants Used
```cpp
#define NUM_FINGERPRINTS 4
#define RELAY_PIN 4
#define ACCESS_DELAY 5000
