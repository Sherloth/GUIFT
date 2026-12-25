# GUIFT — GUIdeless liFT

A personal robotics project by Damian Kmiecik. A small wheeled rover is my test platform for exploring the control, sensing and autonomous movement of machines without a fixed guide rail.

I work with lifts, commissioning, testing and fault-finding. GUIFT is a way to take that experience into mobile robotics while learning embedded C, Python, Linux, communications, mechanical design and control on real hardware.

![GUIFT on the workbench, with gyro telemetry and the enclosure design](media/guift-workbench.jpg)

## Current state — 25 December 2026

- Four-wheel chassis with encoder-equipped motors and a separate motor controller.
- TI MSPM0G3507 microcontroller running embedded C.
- UART motor-control commands, originally tested from a PC using Python.
- Onboard K1 button runs and stops a repeated movement sequence, without a PC.
- New I²C gyroscope fitted in a custom Onshape-designed, 3D-printed enclosure.
- Live three-axis gyro data received over USB serial in WSL/Ubuntu.
- 2,655 stationary gyro samples recorded for calibration.

The rover is not yet navigating autonomously. Turns are currently timed; the next step is to measure the turn angle using the gyro, then add distance sensing and obstacle avoidance.

## How the system fits together

```mermaid
flowchart LR
    K1[K1 button] --> MCU["TI MSPM0G3507<br/>Embedded C"]
    IMU[Gyro module] <-->|I2C| MCU
    MCU <-->|UART1| DRV[Motor controller]
    DRV --> W[Four encoder motors]
    MCU -->|UART0 via USB serial| PC["PC / WSL telemetry"]
```

## Development diary

| When | Milestone |
|---|---|
| Early December 2026 | Chassis built; PC-to-motor serial communications and Python driving tested. |
| 11 December | K1 button control running on the microcontroller; the rover can operate without the PC. |
| Mid-December | Repeated forward/left/forward/right movement loop; timed turns and stopping while a sequence is running. |
| **25 December (Christmas Day)** | Gyro installed, wiring and firmware faults diagnosed, live telemetry established and calibration data collected. Custom sensor enclosure designed and printed. |

More detail: [development log](docs/BUILD_LOG.md).

## Christmas Day: the gyro

Two independent issues prevented the sensor from being detected:

1. **Hardware:** the SCL line measured 0 V even with the controller disconnected. Reworking the solder joint restored the voltage.
2. **Firmware/device identification:** the module sold as an MPU6050 responded at I²C address `0x68`, but its WHO_AM_I register returned `0x70` rather than `0x68`. This is consistent with an MPU6500-compatible device. Updating the identification check allowed the firmware to read the sensor.

![Installed gyro in its printed enclosure](media/gyro-mounted.jpg)

### Initial stationary test

| Axis | Mean (raw counts) | Standard deviation (°/s)* |
|---|---:|---:|
| X | -420.77 | 0.119 |
| Y | -44.38 | 0.113 |
| Z | -637.55 | 0.121 |

*Using the nominal ±250°/s setting, 131 counts/(°/s), and assuming the stationary test conditions reported. These are preliminary zero-rate offsets, not measured angle accuracy.

![Recorded gyro samples](data/2026-12-25/gyro-stationary.png)

[Full test notes](docs/GYRO_TEST.md) · [Raw serial log](data/2026-12-25/gyro_raw.txt) · [CSV dataset](data/2026-12-25/gyro_samples.csv)

## Repository

| Directory | Contents |
|---|---|
| [docs/](docs/) | Build history, wiring and test notes |
| [firmware/](firmware/) | Firmware import instructions; current CCS source snapshot added |
| [cad/](cad/) | Onshape model link and export instructions; CAD files added |
| [data/](data/) | Original logs and processed data from physical tests |
| [media/](media/) | Photos of the actual machine |

## Code origins

I develop and test this project using manufacturer examples, technical documentation and AI-assisted coding/debugging as part of my learning process.

- `firmware/BSP/key.c`: button debounce code from the Yahboom KEY example.
  I added `Key_Handle()` and the `k1_tapped` flag.
- `firmware/empty.c`: my application code: movement sequence, K1 start/stop, gyro polling.
- `firmware/BSP/gyro.c`: software I²C and gyro driver, written for this project using Yahboom training files.
- `firmware/empty.syscfg`: vendor pin configuration, extended with my I²C pins and telemetry UART.

## Next milestones

- [ ] Implement startup self-tests, automatic gyro calibration, visual and audible status indications, and movement lockout on failure.
- [ ] Verify stationary gyro calibration and orientation.
- [ ] Measure repeatability of known 90°/180° turns.
- [ ] Replace time-based turns with angle-based control.
- [ ] Add two ultrasonic range sensors and test obstacle detection.
- [ ] Explore onboard Linux, LiDAR and ROS 2 when the system needs them.

## Known limitations

- Gyro health will be checked at startup. Communication failures during operation will be logged for diagnostics but will not automatically stop the rover.
- No heartbeat will be implemented between the microcontroller and motor controller at this stage.

Accepted for now: small chassis, supervised testing only.

## Disclaimer

This is an experimental hobby rover, not a passenger-carrying lift or certified safety system. The main file is not empty, despite being called empty.c. No lift engineers were harmed during the development of this project. Only their patience.
