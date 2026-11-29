# SmartLab-Guardian-LPC2148
An LPC2148 ARM7-based Secure Laboratory Control System using Embedded C, featuring keypad-based password authentication, RTC-based scheduling, IR remote control, LCD monitoring, and interrupt-driven emergency shutdown.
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

## 🏗️ System Architecture

The LPC2148 acts as the central controller and coordinates all input and output peripherals.

![Block Diagram](block_diagram.png)

```text
       4×4 Keypad       RTC Module
            |               |
            v               v
       +-------------------------+
       |                         |
       |       LPC2148           |

       |     ARM7 Controller     |
       |                         |
       +-------------------------+
            ^               |
            |               |
       TSOP1738 IR          |
       Receiver             |
            ^               v
            |           +------------+
        TV Remote       |   Outputs  |
                        +------------+
                         |    |    |
                        LCD  LEDs Buzzer
                              |
                         Relay Drivers

       External Interrupt Switches
                  |
                  v
               LPC2148
```

## 🔄 Working Principle

### 1. Password Authentication
- The user enters a password using the 4×4 keypad.
- The controller verifies the entered password.
- Access is provided only after successful authentication.

### 2. RTC-Based Scheduling
- The RTC maintains the current date and time.
- The controller checks the current time against predefined laboratory operating hours.
- Equipment operation is restricted outside the permitted schedule.

### 3. IR Remote Control
- A standard TV remote is used to send infrared commands.
- The TSOP1738 receiver detects the incoming IR signals.
- The LPC2148 processes the received commands and controls the connected equipment.

### 4. LCD and Status Indication
- The LCD displays time, authentication status, equipment status, and system messages.
- LEDs indicate the operating condition of the system.
- The buzzer provides audio alerts.

### 5. External Interrupts
Two external interrupts are implemented:

- **Emergency Shutdown:** Provides immediate response to an emergency switch activation and stops the connected equipment.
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

## 📂 Project Structure

```text
SmartLab-Guardian/
│
├── Source_Code/
│   ├── main.c
│   ├── lcd.c
│   ├── kpm.c
│   ├── rtc.c
│   ├── delay.c
│   └── interrupt.c
│
├── Header_Files/
│   ├── lcd.h
│   ├── kpm.h
│   ├── rtc.h
│   ├── delay.h
│   └── defines.h
│
├── Documentation/
│   ├── Project_Abstract.pdf
│   └── Project_Report.pdf
│
└── README.md
```

*Note: Update the folder and file names according to your actual GitHub project structure.*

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

`Embedded C` `ARM7` `LPC2148` `RTC` `IR Communication` `TSOP1738` `UART` `LCD Interfacing` `External Interrupts`

**Project:** SmartLab Guardian – Secure and Automated Laboratory Control System

**Domain:** Embedded Systems

**Controller:** LPC2148 ARM7
