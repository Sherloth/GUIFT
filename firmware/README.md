# Firmware

The final working CCS project lives on the development PC. Built on Yahboom's KEY example, with my own application code and gyro driver. See Code origins in the main README.

## Development environment
- TI Code Composer Studio Theia 15.1
- MSPM0 SDK 2.02.00.05
- TI Arm Clang 4.0.0.LTS
- MSPM0G3507 (BOOTLOADER), UniFlash
- Windows / WSL Ubuntu with USBIPD and pySerial

## Import the current source snapshot
Source directory on the development PC: `C:\ti\RoverK1\KEY`.

Include the exact versions of:
- `empty.c` (application)
- `empty.syscfg` (peripheral/pin configuration)
- `BSP/gyro.c` (sensor interface)
- Any required BSP headers and source, linker command file and CCS project metadata, after checking their redistribution terms.

Keep the relative folder structure. Review any local paths or credentials before committing. Do not publish the full TI SDK, compiler, generated build directories, downloaded vendor examples or device-specific binaries unless their redistribution terms permit it. Build artifacts can be regenerated locally.

This repository contains a snapshot of the current application firmware. The complete CCS project and SDK remain on my development PC.

## Build and inspect
Open the KEY project in CCS, build Debug and use `Debug/KEY.hex` in UniFlash. Confirm the specific bootloader port, verify the flash and keep wheels safe during tests. A previous CRC mismatch should be investigated before relying on a motor-control firmware image.

After programming, connect the USB serial adapter to WSL and view the telemetry:
```bash
python3 -m serial.tools.miniterm /dev/ttyUSB0 115200
```
The Linux device name can change. The USB adapter must be released from WSL before using Windows UniFlash.
