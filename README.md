# BayBot: Your Daily Dose of Care

A low-cost, Baymax-inspired indoor healthcare companion robot for people living alone. BayBot combines vital-sign monitoring, medicine and routine reminders, an SMS emergency alert and simple obstacle-aware movement in one prototype that costs about Tk 6,190 (about US$50).

Course project for **CSE-438: Robotics & Embedded System Lab**, Department of Computer Science and Engineering, University of Asia Pacific.

## Features

- **Health monitoring:** MAX30100 (heart rate and SpO2) and an NTC thermistor (body temperature). Readings are averaged over 30 samples and checked against a normal range.
- **Emergency SMS:** when the averaged reading is out of range, the red LED and buzzer turn on and a SIM800L GSM module sends an SMS to the caregiver.
- **Reminders:** DS3231 RTC with three editable daily alarms stored in EEPROM, a non-blocking buzzer tone, and a button to acknowledge the reminder. Time, date and alarms show on a 20x4 LCD.
- **Chassis and movement:** three HC-SR04 ultrasonic sensors (front, left, right) and an L298N driver with four TT motors, using simple distance rules.
- **Modular design:** three independent Arduino Nano controllers with no control wires between them, so a fault in one module does not stop the others.

## Repository structure

```
BayBot/
|-- BayBot_Chassis.ino      # Nano 1: ultrasonic sensing and motor control
|-- BayBot_Health.ino       # Nano 2: MAX30100, NTC, LCD 16x2, LEDs, buzzer, SIM800L SMS
|-- BayBot_Reminder.ino     # Nano 3: DS3231, LCD 20x4, EEPROM alarms, buzzer, buttons
|-- BayBot_Report_A.pdf     # full project report
|-- BayBot_Workflow.png     # system workflow diagram
|-- baybot_circuit.jpeg     # full circuit diagram
|-- baybot_video.mp4        # demonstration video
`-- README.md
```

## Workflow

![BayBot workflow](BayBot_Workflow.png)

## Circuit diagram

![BayBot circuit diagram](baybot_circuit.jpeg)

## Demo

Watch `baybot_video.mp4` in this repository for the working prototype.

## Hardware

| Part | Quantity |
|---|---|
| Arduino Nano | 3 |
| HC-SR04 ultrasonic sensor | 3 |
| L298N motor driver, TT gear motors and wheels | 1 driver, 4 motors |
| MAX30100 pulse oximeter | 1 |
| NTC temperature sensor | 1 |
| SIM800L GSM module | 1 |
| DS3231 RTC module | 1 |
| LCD 20x4 and LCD 16x2 (I2C) | 1 each |
| 18650 cells (2) with LM2596 buck regulator | 1 set |
| PVC board body | 1 |

## Libraries

Install through the Arduino Library Manager:

- `LiquidCrystal_I2C`
- `MAX30100_PulseOximeter` (MAX30100lib)
- `Wire`, `EEPROM` and `SoftwareSerial` (included with the Arduino IDE)

## How to run

1. Download the repository. For each `.ino` file, put it in a folder with the same name (for example `BayBot_Health/BayBot_Health.ino`), then open it in the Arduino IDE.
2. Select **Arduino Nano** and the correct processor and port.
3. Upload the chassis, health and reminder sketches to their own boards.
4. In the health sketch, set `phone_number` to the caregiver's number.
5. Check the LCD I2C address (`0x27`, `0x3F` or the address in your sketch) with an I2C scanner if the screen stays blank.

## Limitations

- Prototype only. It is not a certified medical device and does not diagnose or treat.
- The health module has not been compared with a reference pulse oximeter or clinical thermometer.
- The chassis has not been tested on a standard indoor obstacle course.
- The user study (n = 53) was a pre-development survey about the idea, not a trial of the finished robot.

## Author

**Aunjolee Nusrath Anu**, Department of Computer Science and Engineering, University of Asia Pacific.

Supervisor: Dr. Nazmun Nahid, University of Asia Pacific.
