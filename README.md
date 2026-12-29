[Watch This Video for a Demo](https://drive.google.com/file/d/1qakswWv190XCMHyKrzpKEI9NKzucn2kO/view?usp=drive_link)
# Arduino Multifunction Control Panel

## Overview

The **Arduino Multifunction Control Panel** is an embedded systems project built around the Arduino Uno R3. It integrates environmental monitoring, mechanical actuation, motor control, and digital output control into one centralized system.

Users interact with the system through an LCD display and a joystick-based interface. The joystick allows navigation between different operating modes and control of the connected electronic and mechanical components.

The project demonstrates how multiple independent subsystems can be integrated into a single microcontroller-based platform.

## Features

The control panel consists of four primary operating modes:

### 1. Environmental Monitoring
- Uses a DHT11 temperature and humidity sensor.
- Measures surrounding temperature in Celsius.
- Measures relative humidity as a percentage.
- Displays environmental measurements on the LCD.
- Demonstrates sensor data acquisition and microcontroller communication.

### 2. Servo Motor Control
- Controls a positional servo motor through the joystick.
- Allows movement in both directions.
- Uses Arduino control signals to adjust the servo's angular position.
- Demonstrates the relationship between electronic inputs and mechanical movement.

### 3. DC Fan Control
- Controls a small DC fan through an ON/OFF interface.
- Uses an NPN PN2222 transistor as an electronic switch.
- Allows the Arduino to control a motor without powering it directly from an output pin.
- Demonstrates transistor switching and external motor power considerations.

### 4. LED Control
- Allows the user to switch an LED ON and OFF.
- Uses digital HIGH and LOW output signals.
- Demonstrates basic digital output control.

## Hardware Components

| Component | Purpose |
|---|---|
| Arduino Uno R3 | Main microcontroller |
| LCD1602 Display | User interface and information display |
| Analog Joystick Module | Menu navigation and user input |
| DHT11 Sensor | Temperature and humidity measurements |
| Servo Motor | Controlled mechanical movement |
| DC Fan (3–6V) | Motor control demonstration |
| PN2222 NPN Transistor | Fan switching circuit |
| LED | Digital output demonstration |
| 220Ω Resistor | LED current limiting |
| Breadboard | Circuit assembly |
| Jumper Wires | Electrical connections |
| External Motor Power Supply | Supplies power to the fan, as required |

## Pin Configuration

| Component | Arduino Pin |
|---|---|
| LCD RS | D12 |
| LCD Enable | D11 |
| LCD D4 | D5 |
| LCD D5 | D4 |
| LCD D6 | D3 |
| LCD D7 | D2 |
| Joystick VRx | A0 |
| Joystick VRy | A1 |
| Joystick SW | A2 |
| Servo Signal | D6 |
| LED | D10 |
| Fan Transistor Control | D9 |
| DHT11 Data | D7 |

**Important:** The LCD contrast potentiometer connects to the LCD's VO pin. The DHT11 module connects to 5V and GND according to its printed pin labels. The fan uses a transistor switching circuit rather than being powered directly by the Arduino. An appropriate flyback diode and common ground are required for the motor circuit.

## Software and Libraries

The project was programmed using the Arduino IDE.

**Programming Language:**
- Arduino C/C++

**Libraries:**
- `LiquidCrystal.h` — LCD display communication.
- `Servo.h` — Servo motor positioning.
- `DHT.h` — DHT11 temperature and humidity sensor communication.
- Adafruit DHT Sensor Library.
- Adafruit Unified Sensor Library.

## How the System Works

The Arduino Uno R3 acts as the central processing unit.

1. The joystick provides user input through its analog axes and push-button switch.
2. The Arduino interprets the joystick input and determines the selected menu option.
3. The LCD displays the available operating modes and relevant information.
4. Depending on the selected mode, the Arduino communicates with the appropriate sensor or controls the corresponding output.
5. The system continuously responds to user inputs and updates the selected function.

This architecture allows multiple electronic and mechanical components to operate through one centralized interface.

## Engineering Concepts Demonstrated

This project incorporates several foundational engineering principles:

### Embedded Systems
- Microcontroller programming.
- Input/output management.
- Peripheral communication.
- Centralized system control.

### Electrical and Electronics Engineering
- Digital and analog signals.
- Transistor switching.
- Circuit design and wiring.
- Power distribution.
- Current-limiting resistors.

### Mechanical Engineering
- Servo-based mechanical actuation.
- Controlled angular positioning.
- Integration of electrical systems with mechanical components.

### Systems Engineering
- Integration of multiple independent subsystems.
- User-interface development.
- Hardware and software troubleshooting.
- Coordinated system operation.

## Real-World Applications

The engineering principles demonstrated in this project are relevant to several industries.

| Application | Connection to Project |
|---|---|
| Smart Greenhouses | Environmental temperature and humidity monitoring |
| Industrial Automation | Centralized electronic control interfaces |
| Robotics | Joystick-controlled servo positioning |
| Automated Ventilation | Microcontroller-controlled cooling fans |
| Building Management | Sensor-based environmental monitoring |
| Embedded Devices | Integration of sensors, actuators, and user interfaces |

### Practical Real-World Implementation

A system based on this project's architecture could be adapted into a small-scale environmental monitoring and automation controller for a greenhouse, laboratory, or controlled storage environment.

For example, a greenhouse controller could use temperature and humidity sensors to monitor environmental conditions, display measurements on an LCD, and activate ventilation equipment when conditions exceed predetermined thresholds.

The servo motor could operate a small adjustable vent or positioning mechanism, while the LED could function as a visual status indicator.

The Arduino would serve as the central controller, processing sensor readings and coordinating the connected outputs.

A practical deployment would require more accurate environmental sensors, appropriately rated switching components, suitable power supplies, and additional safety protections. The DHT11 and current prototype components demonstrate the underlying concepts rather than providing a validated industrial control solution.

This illustrates how the project's combination of sensing, actuation, and centralized control can form the foundation of a larger automated system.

## Challenges and Troubleshooting

During development, several components required individual testing and troubleshooting before the complete system could operate reliably.

Some of the main challenges included:

- Calibrating joystick input for reliable menu navigation.
- Ensuring the servo responded correctly to movement commands in both directions.
- Troubleshooting LED output control.
- Identifying the correct DHT11 library and verifying sensor communication.
- Integrating multiple components while maintaining reliable electrical connections.
- Understanding the power requirements of the DC fan and implementing transistor-based switching.

These challenges reinforced the importance of testing individual subsystems before integrating them into a larger system.

---

**Built Using:** Arduino Uno R3 | C/C++ | LCD1602 | DHT11 | Servo Motor | DC Fan | Joystick | LED

**Project Category:** Embedded Systems / Robotics / Mechatronics / Automation

