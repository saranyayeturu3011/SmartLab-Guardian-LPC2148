# SmartLab Guardian System

A brief 1–2 sentence description of what your SmartLab Guardian System does and what microcontroller/hardware it uses.

---

## System Architecture

<p align="center">
  <img src="images/block_diagram.png" alt="SmartLab Guardian Block Diagram" width="500">
</p>

---

## Hardware Connections

<p align="center">
  <img src="images/hardware-connections.png" alt="Hardware Connections" width="600">
</p>

| Component | Microcontroller Pin | Notes |
| :--- | :--- | :--- |
| Sensor 1 | `GPIO_PIN_X` | e.g., Temperature / Motion |
| Relay / Buzzer | `GPIO_PIN_Y` | e.g., Alert Output |

---

## Repository Structure

* **`src/`** – C source files (`.c`)
* **`include/`** – Header files (`.h`)
* **`images/`** – Block diagrams and wiring schematics (`.png`)
* **`docs/`** – Project documentation and datasheets (`.pdf`)

---

## Documentation

* 📄 [Project Report / Schematic PDF](docs/your-document-name.pdf)

# SmartLab-Guardian-LPC2148
An LPC2148 ARM7-based Secure Laboratory Control System using Embedded C, featuring keypad-based password authentication, RTC-based scheduling, IR remote control, LCD monitoring, and interrupt-driven emergency shutdown.

![Block Diagram](Smart%20Lab%20Guardian%20System.png)
# 🔐 SmartLab Guardian – Secure and Automated Laboratory Control System

## 📌 Project Overview

**SmartLab Guardian** is an embedded-based laboratory automation and security system developed using the **LPC2148 ARM7 microcontroller**.

The system is designed to improve laboratory security, automate equipment operation, reduce energy wastage, and provide emergency protection.

It integrates keypad-based password authentication, Real-Time Clock (RTC) scheduling, infrared remote control, LCD monitoring, and external interrupt mechanisms into a single platform.

## 🎯 Objectives

- Implement password-based authentication for authorized laboratory access.
- Control equipment operation based on predefined working hours using RTC.
- Provide remote equipment control using an IR-based TV remote.
- Display system status, authentication details, and alerts through an LCD.
- Implement external interrupts for emergency shutdown and RTC configuration.
- Improve laboratory safety, security, and energy efficiency.

## ⚙️ Hardware Connections
![Hardware Connections](hardware-connections.png)
## ⚙️ Hardware Requirements
| Component | Purpose |
|---|---|
| LPC2148 (ARM7) | Main microcontroller |
| 16×2 LCD | Displays system status and messages |
| 4×4 Keypad | Password entry and user interaction |
| RTC | Maintains date and time for scheduling |
| TSOP1738 | Receives infrared signals |
| TV Remote | Wireless supervisory control |
| LEDs | Visual status indication |
| Buzzer | Audio alerts |
| Switches | Emergency operation and RTC configuration |
| Relay Drivers | Equipment switching |

## 💻 Software Requirements

- Embedded C
- Keil µVision IDE
- Flash Magic
- LPC2148 device support

## 🏗️ Project Flow Chart

The LPC2148 acts as the central controller and coordinates all input and output peripherals.

![Block Diagram](block_diagram.png)

## 🔄 Working Principle

### 1. Password Authentication
- The user enters a password using the 4×4 keypad.
- The LPC2148 controller verifies the entered password.
- Access is provided only after successful authentication.

### 2. RTC-Based Scheduling
- The RTC maintains the current date and time.
- The controller checks the current time against predefined laboratory operating hours.
- Equipment operation is restricted outside the permitted schedule.

### 3. IR Remote Control Using RC5 Protocol
- A standard TV remote is used to transmit infrared commands using the **RC5 communication protocol**.
- The **TSOP1738 IR receiver** detects the incoming 38 kHz modulated infrared signals.
- The RC5 protocol uses **14-bit Manchester encoding** to transmit command data.
- The LPC2148 decodes the received RC5 signals and processes the corresponding commands.
- Based on the decoded command, the controller operates the connected equipment.

### 4. LCD and Status Indication
- The LCD displays time, authentication status, equipment status, and system messages.
- LEDs indicate the operating condition of the system.
- The buzzer provides audio alerts.

### 5. External Interrupts

Two external interrupts are implemented:

- **Emergency Shutdown:** Provides an immediate response to an emergency switch activation and stops the connected equipment.
- **RTC Configuration:** Allows administrators to enter RTC editing mode and update date and time settings.

## ✨ Key Features

- Password-based access control
- RTC-based operating schedule management
- Wireless IR remote supervision
- LCD-based real-time status display
- LED and buzzer alerts
- Interrupt-driven emergency shutdown
- RTC configuration through an external interrupt
- Centralized laboratory equipment control

## 🚀 Applications

- Educational laboratories
- Engineering and research laboratories
- Industrial training facilities
- Equipment testing centers
- Smart campus automation systems

## 🔮 Future Enhancements

- Integration of Wi-Fi or GSM modules for remote monitoring.
- RFID or fingerprint-based authentication.
- Smoke, gas leakage, and temperature sensor integration.
- Cloud-based monitoring and event logging.
- Mobile application for laboratory supervision.

## 🎓 Conclusion

SmartLab Guardian provides a secure and automated approach to laboratory management by combining password authentication, RTC-based scheduling, infrared remote control, and interrupt-driven safety mechanisms.

The project demonstrates the practical application of **ARM7 microcontrollers, Embedded C programming, peripheral interfacing, RTC communication, infrared communication, and hardware interrupts** in a real-world automation system.

---

## 👩‍💻 Technologies Used

`Embedded C` `ARM7` `LPC2148` `RTC` `IR Communication` `TSOP1738-RC5 Protocol` `UART` `LCD Interfacing` `External Interrupts`

**Project:** SmartLab Guardian – Secure and Automated Laboratory Control System

**Domain:** Embedded Systems

**Controller:** LPC2148 ARM7
