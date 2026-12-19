# Engineering notes

## Hardware versions

- PCB V1 and V1.1 are separate KiCad project revisions. Use the matching schematic, board and project files when reviewing each revision.
- The V1.1 BOM (`PCB/Grubby-V1/Grubby-V1.1.csv`) and drill file (`PCB/Fabrication/DRL/Grubby-V1.1.drl`) are development exports. A complete, verified fabrication package and electrical test results are pending.
- Mechanical V1 preserves the original chassis assembly and parts. Mechanical V2 contains the master and wheel layouts, native SolidWorks models, and STEP/STL exports. Reference models labeled approximate are packaging geometry.

## Firmware interface

The ESP32 sketch uses I2C on GPIO 4 (SDA) and GPIO 5 (SCL), checks ICM-20948 addresses 0x68 and 0x69, and initializes the bus at 100 kHz. UART1 uses GPIO 44 (TX) and GPIO 1 (RX) at 115200 baud, 8N1. The target sample interval is 20 ms (50 Hz).

Each newline-delimited JSON message includes `seq`, `time`, `ax`, `ay`, `az`, `gx`, `gy`, `gz`, `mx`, `my`, `mz` and `temp`. The timestamp is ESP32 uptime in milliseconds. The sketch also prints messages to USB serial for debugging. Measured rates and calibration accuracy depend on the hardware setup.

## Demonstrations

The two original MOV recordings are stored in `media/videos/`. The JPEGs in `media/images/` are extracted frames for inline viewing. These files document live perception and inertial telemetry on a development bench.

## Development artifacts

Keep source CAD, schematics, firmware, and deliberately selected engineering exports under version control. Local KiCad backups, locks, caches, build outputs, credentials and raw recording datasets are excluded. The curated demo files are small enough for ordinary Git storage; use Git LFS for future large binary assets when needed.
