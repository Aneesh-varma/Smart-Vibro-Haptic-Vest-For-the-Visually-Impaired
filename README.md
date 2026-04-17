# Smart-Vibro-Haptic-Vest-For-the-Visually-Impaired
Presenting the software simulation, blueprint, and system architecture of our Smart Vibro-Haptic Vest for Independent Navigation of the Visually Impaired — a wearable assistive innovation designed to improve mobility, safety, and confidence for visually impaired individuals.
# Smart Vibro-Haptic Vest for Independent Navigation of the Visually Impaired

## Overview

The **Smart Vibro-Haptic Vest** is a wearable assistive device designed to help visually impaired individuals navigate safely and independently. It uses multiple sensors to detect obstacles around the user and converts that information into vibration feedback. This creates a silent, intuitive, and real-time awareness system without blocking hearing or requiring handheld tools.

---

## Features

* **360° Obstacle Awareness** using multiple sensors around the vest
* **Real-Time Vibro-Haptic Feedback** based on obstacle direction and distance
* **Hands-Free Navigation Assistance**
* **Silent Operation** (no audio dependence)
* **Distance-Based Vibration Intensity**
* **Modular Design** for upgrades and maintenance
* **Low-Cost & Energy Efficient**

---

## Hardware Components

* **ESP32 Microcontroller**
* **6 Ultrasonic Sensors**
* **2 LiDAR Sensors**
* **6 Vibration Motors (ERM)**
* Rechargeable Battery Pack
* Voltage Regulation Module
* Wires, Connectors, Fabric Vest Structure

---

## Working Principle

1. Sensors continuously scan the surroundings.
2. The ESP32 processes distance and direction data in real time.
3. Corresponding vibration motors activate based on obstacle position.
4. Closer obstacles produce stronger vibrations.
5. Farther obstacles produce lighter vibrations.

This allows the wearer to understand nearby obstacles through touch.

---

## Sensor Layout

* **Front Left** – Ultrasonic + Motor
* **Front Center** – Ultrasonic + Motor
* **Front Right** – Ultrasonic + Motor
* **Left Side** – Ultrasonic + Motor
* **Right Side** – Ultrasonic + Motor
* **Back** – Ultrasonic + Motor
* **Upper Chest** – LiDAR for head-level / distant obstacle detection
* **Rear Upper Zone** – LiDAR for rear detection (optional)

---

## Pin Configuration (Example)

### Ultrasonic Sensors

| Position     | TRIG | ECHO |
| ------------ | ---- | ---- |
| Front Left   | 5    | 18   |
| Front Center | 17   | 16   |
| Front Right  | 4    | 2    |
| Left Side    | 15   | 13   |
| Right Side   | 12   | 14   |
| Back         | 27   | 26   |

### Vibration Motors

| Motor        | Pin |
| ------------ | --- |
| Front Left   | 25  |
| Front Center | 23  |
| Front Right  | 22  |
| Left Side    | 21  |
| Right Side   | 19  |
| Back         | 18  |

---

## Software

Developed using:

* **Arduino IDE**
* **ESP32 Board Package**
* C++ (Arduino Framework)

---

## How to Upload Code

1. Install Arduino IDE.
2. Install ESP32 board support.
3. Connect ESP32 via USB.
4. Select correct board and COM port.
5. Open project `.ino` file.
6. Upload code.

---

## Safety Note

Do **not** connect vibration motors directly to ESP32 GPIO pins. Use:

* Transistor / MOSFET driver circuit
* Flyback diode
* External power source if needed

---

## Future Enhancements

* Bluetooth Mobile App Integration
* Battery Monitoring System
* AI Navigation Assistance
* GPS Tracking
* Voice Assistant Support
* Waterproof Vest Design

---

## Advantages

* Better awareness than white cane alone
* Detects mid-level and overhead obstacles
* Comfortable and wearable
* Quiet and distraction-free
* Affordable compared to guide dogs or advanced systems

---

## Authors

* S Aneesh Varma
* Team Members & Collaborators

---

## License

This project is for academic / research / prototype purposes. Add your preferred license before public release.
