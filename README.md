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

## ⚙️ Block Diagram
![Hardware Connections](hardware_wiring.jpeg)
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

## 🔌 Hardware Pin Connections

| Hardware Component | LPC2148 Pin | Description |
|---|---|---|
| TSOP1738 IR Receiver | P0.20 | Receives decoded infrared signal from the TV remote |
| 4×4 Keypad | P1.18 – P1.25 | Password entry and user interaction |
| LCD Data Pins | P0.8 – P0.15 | Transfers data and commands to the LCD |
| LCD RS | P0.16 | Selects command or data register |
| LCD EN | P0.17 | Enables LCD data/command transfer |
| Device 1 | P0.28 | Controls Device 1 |
| Device 2 | P0.25 | Controls Device 2 |
| Buzzer | P1.17 | Audio alert indication |
| EINT0 | P0.1 | RTC configuration interrupt |
| EINT1 | P0.3 | Emergency shutdown interrupt |


## 🏗️ Project Flow Chart

The LPC2148 acts as the central controller and coordinates all input and output peripherals.

![Block Diagram](smartlab_flowchart.png)

## 🔄 Working Principle

### 1. Password Authentication Using 4×4 Keypad
- The user enters the access password using the 4×4 matrix keypad interfaced with the LPC2148 microcontroller.
- The microcontroller reads the keypad inputs and compares the entered password with the predefined password stored in the program.
- If the password is incorrect, the system prompts the user to try again and repeats the authentication process.
- If the password is correct, the LCD displays a welcome or authentication-success message, and the controller proceeds to check the laboratory operating schedule.

### 2. RTC-Based Laboratory Scheduling
- The Real-Time Clock (RTC) maintains the current date and time, allowing the system to monitor laboratory operating hours.
- The LPC2148 reads the current RTC time and compares it with the predefined laboratory start time and end time.
- If the current time falls within the permitted laboratory schedule, access is granted, and the system initializes the device status for operation.
- If the current time falls outside the specified boundaries, the LCD displays **LAB TIME OVER – ACCESS DENIED**, and laboratory access is restricted.
- The RTC continuously supports time monitoring to ensure that equipment operation follows the configured laboratory schedule.

### 3. IR Remote Control Using RC5 Protocol
- A standard TV remote is used to transmit infrared commands to control the connected laboratory equipment.
- The TSOP1738 IR receiver detects the incoming infrared signals modulated at approximately 38 kHz and provides the demodulated signal to the LPC2148.
- The system uses the RC5 infrared communication protocol to decode remote commands.
- RC5 transmits information using a 14-bit frame consisting of two start bits, a toggle bit, five address bits, and six command bits.
- The received command is decoded by the microcontroller, and the corresponding operation is performed on the connected devices.
- Valid remote commands are used to control the equipment, while invalid or unrecognized commands are ignored, allowing the system to continue its RTC monitoring operation.

### 4. RC5 Manchester Encoding
- The RC5 protocol uses **Manchester encoding**, also known as bi-phase encoding, to represent binary data in the infrared communication frame.
- Each bit is transmitted over a fixed bit period divided into two equal halves, with a transition occurring in the middle of the bit period.
- The direction of the mid-bit transition represents the logical value of the bit. In the commonly used RC5 convention, a high-to-low transition represents logic 1, while a low-to-high transition represents logic 0.
- The Manchester encoding technique provides synchronization and allows the receiver to distinguish between transmitted binary bits based on signal transitions.
- RC5 uses a bit period of approximately 1.778 ms, with each half-bit lasting approximately 889 µs.
- The LPC2148 processes the received signal transitions and timing intervals to reconstruct the 14-bit RC5 frame.
- After decoding, the address and command fields are interpreted to determine the intended remote operation.

### 5. LCD and Status Indication
- The LCD is used to display system information such as the project welcome message, authentication status, RTC date and time, access status, and equipment-control messages.
- During password authentication, the LCD provides feedback regarding the entered password and authentication result.
- During RTC monitoring, it displays the current date and time and relevant laboratory access messages.
- LEDs provide visual indications of the system or equipment operating status.
- The buzzer generates an audio alert during emergency-related operations to notify the user of the system's response.

### 6. External Interrupt Handling
Two external interrupts are implemented in the LPC2148 to handle specific system operations.

**EINT0 – RTC Configuration:**
- EINT0 is used to enter RTC configuration mode.
- When the interrupt is triggered, the LCD displays the configuration menu.
- The administrator can modify the laboratory start time and end time through the RTC editing function.
- After updating the boundaries, the controller reads the current RTC time and compares it with the newly configured schedule.
- If the current time is within the updated boundaries, laboratory access is permitted according to the schedule.
- If the current time is outside the updated boundaries, the LCD displays **LAB CLOSED**, and the system continues RTC monitoring.

**EINT1 – Emergency Shutdown:**
- EINT1 is used to initiate emergency shutdown operations.
- When the emergency interrupt is triggered, the LPC2148 immediately initiates the programmed emergency response.
- The connected Device 1 and Device 2 are switched OFF.
- The buzzer is activated to provide an audio alert.
- The LCD displays the emergency status, indicating that the system has entered emergency handling mode.

### 7. Continuous Monitoring and Remote Operation
- The system continuously monitors RTC timing and interrupt conditions during operation.
- When an external interrupt is triggered, the corresponding RTC configuration or emergency operation is executed.
- When no external interrupt is active, the system checks for commands received from the TV remote.
- If a valid remote command is detected, the corresponding device-control operation is performed.
- If the received command is invalid or no remote command is detected, the system continues RTC monitoring without performing an unintended device operation.
- This continuous monitoring mechanism enables scheduled laboratory access, remote equipment control, RTC configuration, and emergency handling within a single embedded system.

## 📸 Project Output 

### Password
![Pass Fail](./output/pwd_fail.png)
### Password Success
![Pass_Success](./output/pwd_success.png)
### Welcome
![Pass_succ](./output/welcome.png)
![Pass_Success](./output/access_grant.png)
### Live RTC
![RTC](./output/rtc_time.png)
### New Password
![Pass new](./output/new_pass.png)
### Lab Access Denied
![Lab_Denied](./output/access_denied.png)
### Emergency
![Emergency](./output/emergency.png)
### RTC 
![RTC](./output/rtc.png)
![RTC](./output/rtc2.png)
![RTC](./output/date_rtc.png)
![RTC](./output/rtc1.png)
![RTC](./output/rtc2_1.png)
![RTC](./output/rtc2_2.png)
### RTC Start Time
![RTC_hour](./output/start_hr.png)
![RTC_hour](./output/min_start.png)
![RTC_hour](./output/sec_start.png)
### RTC End Time
![RTC_hour](./output/hr_end.png)
![RTC_hour](./output/min_end.png)
![RTC_hour](./output/sec_end.png)
### Out Of Boundary
![Lab_Denied](./output/bound_check_over.png)
### RTC Hour
![RTC_hour](./output/hr.png)
![RTC_hour](./output/hr_.png)
![RTC_hour](./output/invalid_hr.png)
### RTC Sec
![RTC_sec](./output/sec.png)
![RTC_sec](./output/sec_.png)
![RTC_sec](./output/invalid_sec.png)
### RTC Year
![RTC_sec](./output/year.png)
![RTC_sec](./output/year_.png)
![RTC_sec](./output/year_invalid.png)
### Device Status
![device_status](./output/on_off.jpeg)
![device_status](./output/off_off.jpeg)
![device_status](./output/off_on.jpeg)
![device_status](./output/off_off.jpeg)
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

- 🧪 **Educational Laboratories** – Helps manage laboratory access, monitor operating hours, and control laboratory equipment through password authentication and remote operation.
- 🔬 **Engineering & Research Laboratories** – Provides scheduled equipment control, emergency shutdown functionality, and centralized monitoring for laboratory environments.
- 🏭 **Industrial Training Facilities** – Supports controlled operation of training equipment with time-based access management and emergency handling.
- ⚙️ **Equipment Testing Centers** – Enables remote control of connected equipment, monitoring of operating status, and restriction of operation outside predefined time boundaries.
- 🎓 **Smart Campus Automation** – Can serve as a foundation for automated laboratory management and smart infrastructure control within educational institutions.
- 🔐 **Restricted Access Workspaces** – Demonstrates password-based access control combined with RTC scheduling to manage equipment usage during permitted operating hours.
- 🚨 **Safety-Oriented Control Systems** – Illustrates the integration of emergency interrupts, buzzer alerts, and equipment shutdown mechanisms in embedded control applications.

## 🔮 Future Enhancements

- Integration of Wi-Fi or GSM modules for remote monitoring.
- RFID or fingerprint-based authentication.
- Smoke, gas leakage, and temperature sensor integration.
- Cloud-based monitoring and event logging.
- Mobile application for laboratory supervision.

## 🎓 Conclusion

SmartLab Guardian presents a secure, efficient, and automated approach to laboratory management by integrating password-based authentication, RTC-based time scheduling, infrared remote control, and interrupt-driven safety mechanisms. The system ensures that laboratory access and device operation are managed according to predefined time boundaries, while providing a simple interface for user interaction and monitoring.

By using the **4×4 keypad**, the system implements password-based authentication, while the **RTC module** enables time-based laboratory access and continuous schedule monitoring. The **TSOP1738 IR receiver** allows wireless device control through a TV remote using the RC5 protocol, including Manchester encoding for signal transmission and decoding. The **LCD** provides system messages, time information, and device status, while LEDs and a buzzer offer visual and audio indications.

The implementation of **EINT0 and EINT1** further enhances the system by enabling RTC configuration and emergency shutdown operations. These interrupt-based mechanisms allow the system to respond to specific user actions and safety requirements without relying solely on continuous polling.

This project demonstrates the practical application of **ARM7 (LPC2148) microcontroller programming, Embedded C, GPIO interfacing, RTC communication, infrared communication, LCD interfacing, and hardware interrupts** in an embedded automation system.
Overall, this project highlights the role of embedded systems in building smarter, safer, and more efficient laboratory environments.

## 👩‍💻 Technologies Used

`Embedded C` `ARM7` `LPC2148` `RTC` `IR Communication` `TSOP1738-RC5 Protocol` `UART` `LCD Interfacing` `External Interrupts`

**Project:** SmartLab Guardian – Secure and Automated Laboratory Control System

**Domain:** Embedded Systems

**Controller:** LPC2148 ARM7
