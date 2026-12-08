# 🚗 Sabry – Head Motion Controlled Car

And that's how **𝑺𝒂𝒃𝒓𝒚**, our Head-Motion-Controlled Car, came to life! ❤️

Sabry is a wireless robotic car controlled by head movements using an MPU6050 sensor and NRF24L01 wireless communication. It also features ultrasonic obstacle detection, automatic reversing, and a fire detection alarm system.

## ⚙️ System Architecture

Sabry consists of two main units:

### 1. Master Unit – Head Controller 🎮

**Components:**
- Arduino Nano
- MPU6050 (Gyroscope & Accelerometer)
- NRF24L01 Wireless Transceiver

**Working Principle:**

The MPU6050 detects head tilting by measuring acceleration and calculates the Pitch and Roll angles. The Arduino converts these angles into movement commands and transmits them wirelessly through the NRF24L01.

| Head Movement | Command |
|---|---|
| Tilt Forward | F – Forward |
| Tilt Backward | B – Backward |
| Tilt Right | R – Right |
| Tilt Left | L – Left |
| Neutral Position | S – Stop |

### 2. Slave Unit – The Car 🚘

**Components:**
- Arduino Nano
- NRF24L01 Wireless Transceiver
- L298N H-Bridge Motor Driver
- Four DC Motors
- HC-SR04 Ultrasonic Sensor
- Flame Sensor
- Buzzer
- LED Indicator

**Working Principle:**

The Slave Arduino receives wireless commands through the NRF24L01 and controls the four DC motors using the L298N motor driver.

It also includes additional safety features:

- **Obstacle Detection:** The ultrasonic sensor continuously measures the distance to nearby objects. If an obstacle is detected within 20 cm, the car automatically reverses briefly and stops.
- **Fire Detection:** The flame sensor detects fire and activates the buzzer as an alert.
- **Communication Failsafe:** If no wireless command is received for 500 ms, the car automatically stops.

## 🔄 Communication Protocol

The two Arduino Nano boards communicate wirelessly using NRF24L01 modules.

- Communication Channel: 100
- Data Rate: 1 Mbps
- Power Level: RF24_PA_MIN
- Communication Address: `00002`
- Data Type: Single-character commands (`F`, `B`, `L`, `R`, `S`)

## ✨ Key Features

- Hands-free head-motion control.
- Real-time Pitch and Roll detection.
- Wireless NRF24L01 communication.
- Forward, backward, left, right, and stop movements.
- Automatic obstacle detection and reversing.
- Fire detection with buzzer alerts.
- Wireless communication failsafe.

## 🛠️ Technologies Used

- Arduino Nano
- Embedded C/C++
- Arduino IDE
- MPU6050
- NRF24L01
- L298N Motor Driver
- HC-SR04 Ultrasonic Sensor
- Flame Sensor

## 🎯 Project Goal

To develop a hands-free robotic vehicle that combines motion sensing, wireless communication, and safety features, demonstrating practical applications of embedded systems and human-machine interaction.

---

**Made with ❤️, teamwork, and countless debugging sessions!**

### Meet Sabry – Control the car with your head, not your hands! 🚗
