# Development log

## Early December 2026 — chassis and PC control
- Assembled the four-wheel rover with encoder motors, a motor driver and MSPM0 microcontroller.
- Used Python and a serial terminal from the PC to send motor commands and observe encoder data.
- Worked through wiring, USB/serial connectivity, command formatting and motor response issues. Rewired the machine multiple times and reworked the USB cable.
- The purpose was not just to make wheels move but to learn to establish where a fault lives: software, wiring, components or communication.

## 11 December 2026 — K1 onboard control
- Started with the board's KEY example in TI Code Composer Studio (Theia).
- Added logic so the K1 button could toggle a repeated movement sequence. A stopped loop could be interrupted by the button, rather than relying on a connected PC.
- Compiled embedded C, linked it and converted the output to an Intel HEX file; programmed the MSPM0 using UniFlash.

## Mid-December 2026 — repeated movement
- Developed a forward/left/forward/right loop, about two seconds per phase at the selected speed. Timing was used to produce approximate turns.
- The limitations were obvious: the real rotation depends on surface, load and wheel slip. The next goal was sensing the machine's motion instead of assuming the commanded movement occurred.

## 25 December 2026 — Christmas Day, sensor integration

### Mechanical work
- Designed a gyro carrier/enclosure in Onshape and printed it for the rover.
- Mounted the breakout on the chassis and routed the four-wire I²C connection.

### Firmware and communications
- Added software I²C GPIO pins and an independent USB telemetry UART in SysConfig while preserving the existing motor UART and K1 logic.
- Added an embedded C gyro driver and live X/Y/Z serial output.
- Fixed a build warning: the symbol `MPU` collided with the CMSIS Memory Protection Unit macro, so the sensor address constant was renamed.
- Used UniFlash and WSL USB passthrough to load and inspect the firmware. A CRC verification discrepancy was observed during flashing; the program booted and streamed telemetry, but that alone is not proof of flash integrity.

### Fault finding

| Symptom | Investigation | Finding / outcome |
|---|---|---|
| “MPU6050 not found” | Checked sensor power and both I²C lines at the disconnected module | SCL measured 0 V while SDA was about 3 V. Reworked the solder connection; SCL voltage recovered. |
| Detection still failed | Read WHO_AM_I (register 0x75) and I²C status | Bus transaction completed successfully; both lines idle high; identity was decimal 112 / hexadecimal 0x70. |
| Firmware expected another identity | Distinguished the bus address from the chip ID; adjusted the accepted ID check | Module replied at 0x68; accepting 0x70 enabled live three-axis data. |

### Result
Live sensor telemetry working in an Ubuntu/WSL serial console. Recorded 2,655 readings for initial gyro bias/noise analysis. Angular accuracy during real motion still needs to be tested.

The two faults were independent. Restoring the SCL signal fixed the electrical path, but the firmware still rejected the responding device because its identity did not match the expected part. Fixing one problem did not fix the other.
