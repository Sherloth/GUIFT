# Stationary gyro test — 25 December 2026

## Method

The rover streamed the raw signed three-axis gyro readings via UART0 / CH340 USB serial to WSL. The exported log is preserved without changing its bytes in [gyro_raw.txt](../data/2026-12-25/gyro_raw.txt). A normalized numeric CSV contains one row per valid telemetry line, including the first reading. No timestamps were recorded in the source; sample indices are not actual measurement times.

The breakout was mounted upside down. This test assumes the rover was stationary throughout. The nominal sensitivity for the configured ±250°/s range is 131 counts per °/s. This is a stationary zero-rate test, not dynamic angle validation.

## Calculations

- Mean: arithmetic average of each axis, an estimate of zero-rate bias.
- Noise: sample standard deviation of each axis, divided by 131 to obtain °/s.
- All 2,655 valid readings used.
- Example calibrated Z reading: `(raw_z - bias_z) / 131.0`; invert sign when converting from the upside-down sensor to the rover's coordinate convention and verify direction with a physical test.
- The uncorrected Z bias of about −4.87°/s would cause approximately 292° of false angle accumulation over one minute if constant. The difference between the first and last 100-sample Z means is about 0.057°/s, illustrating why temperature, warm-up and repeatability matter.

![Test samples](../data/2026-12-25/gyro-stationary.png)

See [statistics.csv](../data/2026-12-25/gyro_statistics.csv) for exact calculated values.

## What has been established
- Sensor communication works and produces plausible, consistent live readings.
- Stationary bias is substantial but can be estimated from the logged samples.
- Sample-to-sample noise is about 0.11–0.12°/s.

## Not established yet
- Accuracy on known rotations, long-term drift, temperature dependence and vibration effects.
- Whether the sensor scaling exactly matches nominal sensitivity; verify against a measured rotation.
- Reliable closed-loop steering or obstacle avoidance.

Retest with a known physical motion before using integrated angular velocity to command movement. Keep the chassis safe during bench testing.
