# 🚗 AutoGuard CAN: Intelligent Automotive Safety and Monitoring System

## 📌 Overview

AutoGuard CAN is an embedded automotive safety and monitoring system developed using the **LPC2129 ARM7 Microcontroller** and the **Controller Area Network (CAN)** protocol. The project demonstrates distributed embedded communication between multiple CAN-enabled nodes to improve vehicle safety, monitor critical parameters, and provide reliable real-time control.

The system continuously monitors vehicle fuel level, indicator status, and accident conditions. Based on accelerometer sensor data, it detects potential collisions, indicates airbag deployment status, and enables real-time communication between embedded nodes over the CAN bus.

---

## 🎯 Objectives

- Develop a distributed automotive monitoring system using CAN communication.
- Detect accident conditions using an accelerometer sensor.
- Display airbag deployment status based on collision detection.
- Monitor vehicle fuel level using the on-chip ADC.
- Control vehicle indicators through CAN communication.
- Demonstrate reliable inter-node communication in embedded systems.

---

## ✨ Features

- 🚗 CAN Bus based distributed embedded system
- 🛡️ Accident detection using accelerometer data
- 💥 Airbag deployment status indication
- ⛽ Fuel percentage monitoring using ADC
- 💡 Left and Right indicator control
- 📟 LCD display for system status
- ⚡ External Interrupt based indicator switching
- 🔄 Real-time communication between embedded nodes

---

# 🏗️ System Architecture

The project consists of **three independent CAN nodes**.

## 1️⃣ Main Node

Responsibilities:

- Reads accelerometer sensor values
- Detects accident conditions
- Determines airbag deployment status
- Displays system information on LCD
- Receives fuel percentage from Fuel Node
- Sends indicator commands to Indicator Node

---

## 2️⃣ Fuel Node

Responsibilities:

- Reads fuel sensor using LPC2129 ADC
- Calculates fuel percentage
- Sends fuel data to Main Node through CAN

---

## 3️⃣ Indicator Node

Responsibilities:

- Receives CAN messages from Main Node
- Controls Left Indicator
- Controls Right Indicator
- Turns indicators OFF based on received command

---

# 🔄 CAN Communication Flow

```
Fuel Node
     │
     │ Fuel Percentage
     ▼
 Main Node
     │
     │ Indicator Commands
     ▼
Indicator Node
```

---

# 🛠 Hardware Requirements

- LPC2129 ARM7 Microcontroller
- MCP2551 CAN Transceiver
- LCD Display
- MMA7660 Accelerometer
- Fuel Gauge
- LEDs
- Push Buttons
- USB to UART Converter

---

# 💻 Software Requirements

- Embedded C
- Keil µVision
- Flash Magic

---

# 📂 Project Structure

```
AutoGuard-CAN/
│
├── Main_Node/
│   ├── main.c
│   ├── lcd.c
│   ├── lcd.h
│   ├── can.c
│   ├── can.h
│   └── ...
│
├── Fuel_Node/
│   ├── main.c
│   ├── ADC.c
│   ├── ADC.h
│   ├── ADC_defines.h
│   └── ...
│
├── Indicator_Node/
│   ├── main.c
│   ├── interrupt.c
│   ├── interrupt.h
│   ├── can.c
│   ├── can.h
│   └── ...
│
├── Images/
│
└── README.md
```

---

# ⚙️ Working Principle

1. Fuel Node continuously reads fuel sensor data using the ADC.
2. Fuel percentage is calculated.
3. Fuel information is transmitted to Main Node via CAN.
4. Main Node continuously monitors accelerometer values.
5. If collision exceeds the configured threshold:
   - Accident is detected.
   - Airbag deployment status is displayed.
6. External interrupts generate indicator requests.
7. Main Node sends indicator commands over CAN.
8. Indicator Node controls LEDs based on received commands.

---

# 📡 Communication Protocol

- Controller Area Network (CAN)
- Distributed multi-node architecture
- Reliable real-time communication
- Message ID based arbitration

---

# 🧠 Embedded Concepts Used

- Embedded C Programming
- LPC2129 ARM7 Architecture
- General Purpose I/O
- ADC (Analog-to-Digital Converter)
- External Interrupts
- CAN Interface
- LCD Interfacing
- Sensor Interfacing

---

# 🚀 Future Improvements

- GSM based emergency alert system
- GPS location tracking
- Bluetooth mobile monitoring
- Cloud-based vehicle diagnostics
- Real-time data logging
- Mobile application integration

---

# 👨‍💻 Developed By

**Nagendra Vallaparapu**

B.Tech – Electrical and Electronics Engineering

Embedded Systems Engineer

---
