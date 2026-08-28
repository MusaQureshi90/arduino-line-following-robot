# 🤖 Autonomous Arduino Line-Following Robot

An embedded robotics project featuring an autonomous 2-wheel drive vehicle designed to navigate structured track paths using optical feedback from dual Infrared (IR) sensors and directional pulse-width modulation (PWM) via an L298N H-Bridge motor driver.

---

## ⚡ Hardware Components

* **Microcontroller:** Arduino UNO R3 (ATmega328P)
* **Actuation:** 2x DC TT Gear Motors with Rubber Wheels
* **Motor Controller:** L298N Dual H-Bridge Motor Driver Module
* **Sensory Input:** 2x Digital Infrared (IR) Line Tracking Sensor Modules
* **Power Delivery:** 2x 18650 Rechargeable Li-ion 3.7V Batteries (7.4V Total) in Series

---

## 🔌 Circuit & Hardware Architecture

The control logic reads digital feedback from the left (`Pin 12`) and right (`Pin 11`) IR sensors. Differential drive speed and steering are executed through PWM signals on `Pin 5` and `Pin 10` alongside directional gate switching (`Pins 6, 7, 8, 9`).

![Circuit Diagram](circuit_diagram.png)

---

## ⚙️ Control Logic Matrix

| Left Sensor | Right Sensor | Robot Action | Left Motor | Right Motor |
| :--- | :--- | :--- | :--- | :--- |
| `0` (White) | `0` (White) | Forward | FORWARD (PWM: 120) | FORWARD (PWM: 100) |
| `1` (Black) | `0` (White) | Steer Left | STOP | FORWARD (PWM: 100) |
| `0` (White) | `1` (Black) | Steer Right | FORWARD (PWM: 120) | STOP |
| `1` (Black) | `1` (Black) | Stop / Hold | STOP | STOP |

---

## 💻 How to Deploy

1. Open `LineFollowerCar.ino` in the **Arduino IDE**.
2. Connect your Arduino UNO board via USB cable.
3. Select **Board: Arduino Uno** and the matching **COM Port** under `Tools`.
4. Click **Upload** (`Ctrl + U`).

---

## 👤 Author
**Muhammad Musa Qureshi**
* **GitHub:** [@MusaQureshi90](https://github.com/MusaQureshi90)
* **LinkedIn:** [Musa Qureshi](https://www.linkedin.com/in/musaqureshi90/)
