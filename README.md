ESP32 Wi-Fi Smart Parking Management System

Rajan Robotics – Vision to Reality

Project Overview

The ESP32 Wi-Fi Smart Parking Management System is an IoT-based parking prototype designed to monitor vehicle occupancy and automate an entry barrier.

The system uses three IR obstacle sensor modules:

- One sensor to detect vehicles at the entry.
- One sensor to monitor Parking Slot 1.
- One sensor to monitor Parking Slot 2.

An SG90 servo motor operates the entry barrier. The ESP32 checks parking availability before allowing entry.

A Wi-Fi web dashboard displays the status of each parking slot and the total available spaces.

Features

- Automatic vehicle detection at the entrance
- Monitoring of two parking slots
- Automatic servo-controlled entry barrier
- Real-time parking availability
- Red and green LED indicators
- Buzzer alert when parking is full
- Wi-Fi-based web dashboard
- Smartphone and laptop access
- No internet connection required

Hardware Requirements

Component| Quantity
ESP32 DevKit V1| 1
IR Obstacle Sensor Modules| 3
SG90 Servo Motor| 1
Red LED| 1
Green LED| 1
220Ω Resistors| 2
Active Buzzer| 1
Regulated 5V Supply| 1
Jumper Wires| As required
Parking Model| 1

Pin Connections

Component| ESP32 GPIO
Entry IR Sensor OUT| GPIO 32
Slot 1 IR Sensor OUT| GPIO 34
Slot 2 IR Sensor OUT| GPIO 35
Servo Signal| GPIO 18
Red LED| GPIO 25
Green LED| GPIO 26
Active Buzzer| GPIO 27

Power Connections

- IR sensors: use a supply voltage supported by the module, preferably 3.3V for direct ESP32-compatible outputs.
- Servo: external regulated 5V supply.
- ESP32: USB or a suitable regulated supply.
- Connect all grounds together.
- Use 220Ω resistors with the LEDs.

Important: GPIO 34 and GPIO 35 are input-only pins without internal pull-ups. Ensure sensor output signals never exceed 3.3V.

Software Requirements

- Arduino IDE
- ESP32 board package
- ESP32Servo library

Install ESP32Servo through:

Arduino IDE → Library Manager → Search for ESP32Servo → Install.

Wi-Fi Configuration

The ESP32 creates its own Wi-Fi access point.

Parameter| Value
SSID| Rajan_Robotics
Password| RR123456
Dashboard IP| 192.168.4.1

How to Use

1. Assemble the parking model.
2. Position the entry IR sensor near the entrance.
3. Place one IR sensor at each parking slot.
4. Connect the SG90 servo to the entry barrier.
5. Connect the LEDs and buzzer.
6. Upload the Arduino sketch.
7. Connect your smartphone to the Rajan_Robotics Wi-Fi network.
8. Enter password RR123456.
9. Open http://192.168.4.1 in a browser.
10. Place miniature vehicles in the parking slots to test occupancy.
11. Trigger the entry sensor to test automatic barrier operation.

Working Principle

1. The two parking IR sensors continuously detect whether their respective slots are occupied.
2. ESP32 calculates the number of occupied and available slots.
3. The green LED indicates that parking space is available.
4. The red LED indicates that the parking area is full.
5. When a vehicle is detected at the entrance, ESP32 checks parking availability.
6. If a space is available, the servo opens the barrier temporarily and then closes it.
7. If all slots are occupied, the barrier remains closed and the buzzer gives an alert.
8. The Wi-Fi dashboard displays the current parking status.

Movement and Control Logic

Parking Condition| Barrier| Indicator
At least one free slot| Opens for entry detection| Green LED
Both slots occupied| Remains closed| Red LED + buzzer
No vehicle at entrance| Remains closed| Based on slot availability

Applications

- Shopping mall parking prototypes
- Office parking demonstrations
- College and school projects
- Smart city demonstrations
- Automated parking models
- IoT-based vehicle management

Learning Outcomes

- IR sensor interfacing
- ESP32 digital input/output
- Servo motor control
- Automatic decision-making
- Wi-Fi access point configuration
- Web server development
- Real-time monitoring
- IoT-based parking management

Limitations

- This prototype monitors two parking slots only.
- Vehicle detection depends on correct IR sensor positioning.
- The entry sensor triggers a temporary barrier opening; it does not independently count vehicle exits.
- The system is an educational demonstration and is not a complete commercial parking-control system.

Safety Notes

- Use a regulated external 5V supply for the servo.
- Connect all grounds together.
- Never apply 5V directly to ESP32 GPIO pins.
- Test the servo barrier without a vehicle first.
- Keep the model barrier lightweight and free from obstructions.

Project Information

Project Number: 18
Project Name: ESP32 Wi-Fi Smart Parking Management System
Organisation: Rajan Robotics
Tagline: Vision to Reality
Registration: UDYAM-TN-27-0023934

License

This project is provided for educational and demonstration purposes. You may adapt it for learning and non-commercial projects with appropriate attribution.

---

![ESP32 Smart Parking Management System - Rajan Robotics](ESP32_Smart_Parking_Management_System.png)

---

Rajan Robotics – Vision to Reality
