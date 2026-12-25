# Hardware and wiring

## Control board
- Yahboom rover expansion board with TI MSPM0G3507 (Arm Cortex-M0+).
- Four encoder motors on a separate Yahboom motor controller.
- MSPM0 motor UART1: PB6 TX, PB7 RX; 115200 baud.
- USB telemetry UART0: PA10 TX, PA11 RX; 115200 baud, 8N1.
- Onboard K1 button and D1 LED.

## Gyro module
GY-521 marked MPU-6050; observed WHO_AM_I is 0x70 (consistent with an MPU6500-compatible part, exact silicon not independently verified).

| Expansion board | Breakout | Function |
|---|---|---|
| IIC 5 V | VCC | Supply to the breakout's onboard regulator |
| GND | GND | Common ground |
| PA12 | SCL | Clock, software I²C |
| PA13 | SDA | Bidirectional data, software I²C |

AD0 (ADD) is low, selecting the 7-bit device address 0x68. Auxiliary XDA/XCL and interrupt outputs are unused. Check supply and idle SCL/SDA voltage before connecting any replacement module; supply voltage and logic voltage are not the same thing. The communication pins are operated open-drain by releasing the line or driving it low.

The gyro is installed upside down; the Z rotation direction is reversed relative to upright mounting. Confirm the real axis directions with known manual motion before using them in control logic.

## Planned ultrasonic sensors (not yet installed)
Standard HC-SR04 modules have 5 V ECHO outputs. Use a voltage divider on each echo line to protect 3.3 V MCU pins: 2.2 kΩ from ECHO to the input node, 3.3 kΩ from that node to ground (about 3.0 V nominal). Confirm unused GPIO assignments in SysConfig and use independent trigger/echo channels. No obstacle-avoidance function yet.
