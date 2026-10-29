
# Autonomous Mobile Manipulator

An ongoing robotics engineering project focused on developing an autonomous mobile robot with computer vision, embedded motor control, FPGA acceleration, custom power electronics, and a 6-DOF robotic arm.

## Project Overview

The goal is to design and integrate a modular robotic platform capable of navigating its environment, detecting and tracking objects, and eventually interacting with them through a robotic manipulator.

The system combines a Raspberry Pi 5 for high-level processing, an ESP32-S3 for real-time embedded control, and an FPGA for experimental hardware acceleration.

## System Architecture

| Component | Function |
|---|---|
| Raspberry Pi 5 (8 GB) | Computer vision, AI, navigation, high-level control |
| ESP32-S3 | Motor control, encoder feedback, IMU communication |
| FPGA | Planned acceleration of selected robotics and AI workloads |
| ICM-20948 | Inertial measurement and motion feedback |
| Four DC motors with encoders | Mecanum-wheel mobile platform |
| Six serial bus servos | Planned robotic arm and gripper |
| Custom KiCad PCB | Battery management, power regulation and distribution |

## Hardware Design

The mobile platform is designed around a 3S lithium-polymer battery system.

The custom PCB includes designs for:

- BQ40Z50-R2 battery management
- Reverse-polarity protection
- Regulated 5 V, 3.3 V, and 7.4 V supplies
- Motor driver interfaces
- ESP32-S3 and IMU integration
- Communication and power connectors

The hardware is under active development and has not yet completed full system validation.

## Embedded Firmware

The ESP32-S3 is responsible for low-level robot control, including:

- Communication with the Raspberry Pi using UART
- Reading IMU measurements over I2C
- Processing motor encoder feedback
- Generating motor control signals
- Future integration of serial bus servos

Firmware is stored in `firmware/esp32/`.

## Computer Vision

The Raspberry Pi uses Python, OpenCV, and Picamera2 to acquire and process camera frames.

Implemented development milestones include:

- Raspberry Pi Camera Module 3 integration
- Live camera acquisition
- FPS monitoring
- Image and video capture
- Color-based object tracking, including a red ball

The vision software is stored in `software/raspberry-pi/`.

## FPGA Acceleration

The FPGA subsystem explores dedicated hardware acceleration for robotics workloads, potentially including image processing, neural network inference, and low-latency computations.

Implementation and performance benchmarks will be documented as they become available.

## Robotic Arm

A six-servo robotic arm is being designed with:

- Two shoulder axes
- One elbow axis
- Two wrist axes
- One gripper axis

The design uses serial bus servos with a dedicated 7.4 V power supply.

Mechanical design and torque analysis are ongoing.

## Repository Structure

- `hardware/` — KiCad electronics, robot arm mechanical design and component references
- `firmware/` — ESP32-S3 embedded firmware
- `software/` — Raspberry Pi applications
- `fpga/` — Hardware description language and verification
- `docs/` — Architecture and engineering documentation
- `media/` — Project images and demonstrations

## Development Status

This project is an active engineering prototype. Subsystems are developed and tested independently before final integration.

## Future Development

- Complete PCB layout and electrical verification
- Integrate motor drivers and encoders
- Implement closed-loop motion control
- Add odometry and navigation
- Develop FPGA acceleration modules
- Design and assemble the robotic arm
- Integrate perception, navigation, and manipulation

## Author

Tyler Kometani

Electrical Engineering — Stevens Institute of Technology

[Portfolio](https://tkometani0512.github.io) | [GitHub](https://github.com/tkometani0512)
