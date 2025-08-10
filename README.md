# FSM Object Avoidance Rover

![Arduino](https://img.shields.io/badge/Microcontroller-Arduino-blue?logo=arduino)
![License](https://img.shields.io/badge/License-MIT-green)
![Status](https://img.shields.io/badge/Status-Active-success)
![PRs Welcome](https://img.shields.io/badge/PRs-Welcome-orange)
[![Made by Heleena Robert](https://img.shields.io/badge/Made%20by-Heleena%20Robert-8A2BE2?style=flat-square)](https://github.com/HeleenaRobert)

![Project Banner](assets/banner.png)

An Arduino-based rover that uses a **Finite State Machine (FSM)** for intelligent obstacle avoidance. This project has two progressive versions:  

- **v3:** FSM-driven obstacle avoidance with smart recovery  
- **v4:** FSM + Bluetooth logging + buzzer alert for hybrid control  

---

## 🚗 Project Overview

This rover builds upon reactive avoidance by using **FSM architecture** to manage states like moving forward, scanning, avoiding left/right, and recovering from dead-ends. The advanced version integrates **Bluetooth monitoring** and a **buzzer alert** for hybrid manual-supervised control.

---

## 🔧 Versions

### **v3: FSM Avoidance**

- **Description:**  
  Implements a **Finite State Machine** to manage obstacle detection, scanning with a servo, and intelligent recovery from blocked paths.
- **Key Features:**
  - FSM-driven behavior control.
  - Servo scanning for left/right clearance.
  - Path memory for smarter recovery.
  - LED indicator during scanning.
- **System Workflow:**  
  ![v3 Workflow](assets/workflow_v3.png)

---

### **v4: FSM + Bluetooth & Buzzer**

- **Description:**  
  Extends v3 with Bluetooth logging to monitor rover activity via a smartphone/PC and adds a buzzer alert during obstacle detection.
- **Key Features:**
  - FSM core + Bluetooth state logging (HC-05).
  - Buzzer alert for obstacle detection.
  - Hybrid supervised control: monitor states in real time.
- **System Workflow:**  
  ![v4 Workflow](assets/workflow_v4.png)

---

## 🛠️ Hardware Requirements

- Arduino Uno (with Adafruit Motor Shield mounted)
- Ultrasonic sensor (HC-SR04)
- DC motors (x2) with wheels and chassis
- Servo motor
- LED indicator (v3 & v4)
- HC-05 Bluetooth module (v4 only)
- Buzzer (v4 only)
- Breadboard and jumper wires
- 9V battery or external power source

---

## 💻 Software Requirements

- **Arduino IDE** (latest version)
- Libraries:
  - [AFMotor](https://github.com/adafruit/Adafruit-Motor-Shield-library)
  - [Servo](https://www.arduino.cc/en/reference/servo)
  - [SoftwareSerial](https://www.arduino.cc/en/Reference/softwareSerial) *(v4 only)*

Install libraries via **Arduino IDE → Sketch → Include Library → Manage Libraries**.

---

## ▶️ How to Run

1. Clone this repository:

   ```bash
   git clone https://github.com/HeleenaRobert/fsm-object-avoidance-rover.git
   ```

2. Open Arduino IDE and load the `.ino` file from `v3_fsm/` or `v4_fsm_bluetooth/`.
3. Select **Board: Arduino Uno** and correct **Port**.
4. Upload the code and power the rover.
5. For v4: Pair HC-05 Bluetooth (Default PIN: 1234) and open a serial monitor app.

---

## 📂 Repository Structure

```Structure
fsm-object-avoidance-rover/
│
├── assets/
│   ├── banner.png
│   ├── v3_bot.png
│   ├── v4_bot.png
│   ├── workflow_v3.png
│   └── workflow_v4.png
│
├── v3_fsm/
│   └── fsm_avoidance/
│       └── fsm_avoidance.ino
│
├── v4_fsm_bluetooth/
│   └── fsm_bluetooth_avoidance/
│       └── fsm_bluetooth_avoidance.ino
│
├── README.md
├── requirements.txt
├── LICENSE
└── .gitignore
```

---

## 📷 Visual Example

| FSM Avoidance Sample | FSM Bluetooth Avoidance Sample |
|---------------------|------------------|
| ![V3 Bot Example](assets/v3_bot.png) | ![V4 Bot Example](assets/v4_bot.png) |

![AI Generated](https://img.shields.io/badge/AI%20Generated-%23CC5500?style=flat&logoColor=black&labelColor=CC5500&color=CC5500)

---

## 🔮 Next Steps

- Integrate **sensor fusion** (IR + ultrasonic) for improved detection.
- Add **PID-based motor speed control** for smoother navigation.
- Expand hybrid control with a **custom mobile app UI**.

---

## 📝 License

This project is licensed under the [MIT License](LICENSE).

---

## 👩‍💻 Author

Developed by [Heleena Robert](https://github.com/HeleenaRobert).
