# Dual-Axis-Solar-Tracker
An Arduino-based automated solar tracking system that adjusts the orientation of a solar panel along two axes (Azimuth and Elevation) using four Light Dependent Resistors (LDRs) and two servo motors.

## 1. Project Overview

The objective of this project is to develop a dual-axis solar tracking system that continuously aligns a solar panel towards the direction of maximum light intensity.

Unlike fixed solar panels, this system uses real-time light sensing and servo-based actuation to adjust the panel's horizontal and vertical orientation.

## 2. Project Objectives

- Develop an automated dual-axis solar tracking mechanism.
- Implement a closed-loop feedback control system using four LDR sensors.
- Control horizontal and vertical panel movement using two servo motors.
- Reduce unnecessary motor movements using a calibrated deadband.

## 3. Working Principle

The system uses four LDR sensors arranged in a quadrant configuration:

- Top Left (TL)
- Top Right (TR)
- Bottom Left (BL)
- Bottom Right (BR)

An opaque partition separates the sensors to detect differences in light intensity.

The Arduino reads the four sensor values and calculates the average illumination on the top, bottom, left and right sides.

Based on the difference in illumination, the controller adjusts the two servo motors:

- **Azimuth:** Controls horizontal rotation.
- **Elevation:** Controls vertical movement.

The process repeats continuously until the light intensity differences fall within the predefined tolerance range.

## 4. Hardware Components

- Arduino Uno (ATmega328P)
- 4 × Light Dependent Resistors (LDRs)
- 2 × Servo Motors
- Breadboard and connecting wires
- Solar panel mounting structure
- Power supply

## 5. Circuit Diagram

The following circuit represents the Tinkercad simulation setup.

![Solar Tracker Circuit](./tinkercad_circuit.png)

### Pin Configuration

| Component | Arduino Pin |
|---|---|
| Top-left LDR | A0 |
| Top-right LDR | A1 |
| Bottom-left LDR | A2 |
| Bottom-right LDR | A3 |
| Horizontal Servo | D12 |
| Vertical Servo | D11 |

## 6. Software Implementation

The firmware is developed using Arduino C++ and the Servo library.
### Arduino Source Code

[View Arduino Source Code](./dualaxis_solar_panel_tracker.ino)

Key features of the control algorithm:

- Reads each LDR four times and averages the readings to reduce noise.
- Calculates horizontal and vertical light intensity differences.
- Uses a deadband tolerance of 40 to prevent unnecessary movements.
- Adjusts servo positions incrementally by 1 degree.
- Restricts servo movement within predefined mechanical limits.

### Control Parameters

| Parameter | Value |
|---|---:|
| Horizontal deadband | 40 |
| Vertical deadband | 40 |
| Control delay | 25 ms |
| Horizontal range | 10°–170° |
| Vertical range | 30°–150° |
| Initial servo position | 90° |

## 7. Working Demonstration

[Watch the Solar Tracker Working Demonstration](./solar_tracker_background_blurred_h264.mp4)


## 8. Project Documentation

Refer to the complete project report for detailed hardware design, control methodology, implementation and performance discussion.

[View Project Report](./Dual-Axis_Solar_Tracker_Report_submission.pdf)

## 9. Team

Developed as a group project by undergraduate students of the Department of Mechanical Engineering, IIT Kharagpur.

**Academic Term:** Autumn Semester 2026

---

**Technologies Used:** Arduino C++ | Arduino Uno | LDR Sensors | Servo Motors | Tinkercad
