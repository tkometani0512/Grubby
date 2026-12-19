# Grubby | Autonomous Mobile Manipulator

**Robotics engineering portfolio · Embedded systems · Computer vision · Custom electronics · Mechanical design**

Grubby is an evolving mobile robotics platform designed to combine perception, embedded control, power electronics, and an eventual robotic manipulator. Current development focuses on bench-tested perception and inertial telemetry, alongside custom PCB and mecanum-drive chassis design.

**Project status:** Active prototype · Subsystem development and integration

## Development highlights

<table>
  <tr>
    <td align="center" width="50%"><a href="media/videos/IMG_6550.MOV"><img src="media/images/imu-telemetry-bench.jpg" alt="Inertial telemetry dashboard and breadboard electronics" width="480"></a><br><b>Inertial telemetry</b><br>Live orientation and sensor readouts from the bench setup.<br><a href="media/videos/IMG_6550.MOV">Watch the original demonstration (21 s)</a></td>
    <td align="center" width="50%"><a href="media/videos/IMG_6534.MOV"><img src="media/images/vision-bench.jpg" alt="Live camera with object detection overlays and development hardware" width="240"></a><br><b>Computer vision</b><br>Live camera feed, YOLO detections and simulated control status.<br><a href="media/videos/IMG_6534.MOV">Watch the original demonstration (25 s)</a></td>
  </tr>
</table>

*Stills are extracted from the original development videos. The demonstrations show individual subsystems operating on the bench.*

## System architecture

```mermaid
flowchart LR
    Camera[Camera Module 3] --> Pi[Raspberry Pi 5]
    IMU[ICM-20948 IMU] -->|I2C| ESP[ESP32-S3]
    ESP -->|UART telemetry| Pi
    Pi -. planned commands .-> ESP
    ESP -. planned control .-> Drive[Four mecanum-wheel motors and encoders]
    ESP -. planned control .-> Arm[Serial bus servos / manipulator]
    Pi -. planned acceleration .-> FPGA[FPGA]
    Power[3S battery management and custom PCB] -. planned power distribution .-> Pi
    Power -.-> ESP
    Power -.-> Drive
    Power -.-> Arm
```

| Subsystem | Role | Development status |
| --- | --- | --- |
| Raspberry Pi 5 (8 GB) + camera | High-level processing and perception | Bench demonstrated |
| ESP32-S3 + ICM-20948 | Inertial sensing and UART telemetry | Firmware available; bench demonstrated |
| Custom KiCad electronics | Battery management, regulation, distribution and interfaces | PCB design in progress |
| Mecanum-drive chassis | Mechanical integration of four motors and wheels | CAD in progress |
| Drive control | Encoder feedback, motor commands and closed-loop motion | Planned integration |
| FPGA | Experimental image processing and AI acceleration | Planned |
| Six-servo robotic arm | Mobile manipulation and gripper | Planned |

## Hardware and electronics

The platform is designed around a 3S lithium-polymer battery and a custom power/control PCB. The KiCad project contains V1 and V1.1 schematic, board, and project files, alongside custom footprints and the ICM-20948 sensor library. The architecture includes the BQ40Z50-R2 battery-management IC, reverse-polarity protection, 5 V, 3.3 V and 7.4 V supply stages, motor interfaces, ESP32-S3 and inertial sensing. The V1.1 BOM and drill export are available for engineering review. Full electrical validation, manufacturing readiness and system-level power testing are pending.

- [PCB schematics and layouts](PCB/Grubby-V1/)
- [V1.1 bill of materials](PCB/Grubby-V1/Grubby-V1.1.csv)
- [Fabrication drill output](PCB/Fabrication/DRL/)
- [Custom footprints](PCB/footprints/) and [sensor models](PCB/symbols/)

Mechanical development progressed from the original V1 chassis to V2 master and wheel layouts. The repository includes native SolidWorks files as well as STEP reference geometry and an STL chassis export. V2 contains packaging work for 80 mm mecanum wheels, the JGB37-520B motor reference and a 4040 base mount. Mechanical integration and validation continue.

- [V1 chassis CAD](hardware/V1/chassis/)
- [V2 mechanical design](hardware/V2/)

## Firmware and software

The available [ESP32 firmware](firmware/esp32/IMU_ESPtoPI.ino) uses the Adafruit ICM-20948 and Unified Sensor libraries to acquire accelerometer, gyroscope, magnetometer, and temperature data over I2C. It emits newline-delimited JSON over UART at 115200 baud with sequence number and timestamp, targeting a 50 Hz sampling interval. The live orientation dashboard in the demonstration visualizes inertial measurements and stream health.

The Raspberry Pi vision prototype uses Python, OpenCV and Picamera2. Earlier development included live camera capture, FPS monitoring, image and video recording, and HSV/color-based tracking. The latest demonstration also shows YOLO object-detection overlays, target selection information, camera and inference timing, and simulated motion-control status. The Pi application and dashboard source are not currently present in this repository. Autonomous physical navigation and manipulation remain development goals.

## Development roadmap

| Status | Milestones |
| --- | --- |
| **Bench demonstrated** | Live camera acquisition; object detection and tracking interface; inertial sensor acquisition and telemetry; live orientation dashboard |
| **In progress** | V1.1 PCB design and fabrication planning; V2 chassis CAD; sensor and software integration |
| **Planned** | PCB electrical verification; motor/encoder integration; mecanum kinematics and closed-loop drive control; odometry and autonomous navigation; FPGA acceleration; six-servo arm design and assembly; integrated perception-to-manipulation testing |

## Repository layout

| Location | Contents |
| --- | --- |
| [`PCB/`](PCB/) | KiCad source, footprints, sensor library, BOM and drill export |
| [`hardware/`](hardware/) | Versioned SolidWorks and interchange CAD for the chassis and wheel layouts |
| [`firmware/`](firmware/) | ESP32-S3 IMU acquisition and UART telemetry sketch |
| [`docs/`](docs/) | Engineering notes and repository documentation |
| [`media/`](media/) | Original development videos and representative stills |

Raspberry Pi applications and FPGA HDL/verification are planned repository components, pending their source files.

## About the author

**Tyler Kometani** · Electrical Engineering, Stevens Institute of Technology

[Portfolio](https://tkometani0512.github.io) · [GitHub](https://github.com/tkometani0512)
