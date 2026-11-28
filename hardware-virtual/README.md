# APOLO Virtual Hardware Board

This package implements a software hardware-emulation model in Python. It is not a physical circuit and does not energize outputs.

## Virtual devices
- **APOLO Virtual BMS 16S:** cell-voltage and temperature channels, pack voltage, voltage-only SoC estimate, cell-imbalance detection, balancing-channel requests and protection fault reporting.
- **APOLO Virtual Safety Controller:** latched fault supervisor and permanent output inhibit.
- **APOLO Virtual Power Module:** stateful synchronous buck/boost control-loop model with soft-start, simulated power-good, UVLO, OVLO, OVP, OCP, OTP, power limit and BMS interlock.
- **Virtual I²C bus:** address enumeration, register access permissions and collision checks.
- **Virtual USB-C PD policy engine:** simulated fixed PDO contract acceptance/rejection; no CC pins or physical PHY.
- **Positivo Unique TV S2065 profile:** reference-only 19 V, 3.42 A, 64.98 W target and reported 5.5 x 2.5 mm barrel connector dimensions. Polarity and physical jack measurements remain unverified.

## Runtime integration
The board snapshot is exposed by Host Agent at:
- `GET /v1/virtual-hardware/snapshot`
- `GET /v1/laptop/positivo-s2065/compatibility`

The Android app's Hardware screen reads the board snapshot. The Connection screen can request the S2065 compatibility profile through the Host Agent.

## Data provenance and hard safety boundary
Every emulated reading is marked synthetic or calculated. The model never reads physical ADCs, temperature probes, battery taps, USB-C CC pins, GPIO or PWM. `physical_switching`, `physical_output_enable` and board `power_output_enabled` remain false. The SoC estimate is a simple voltage interpolation for simulation only and is not a calibrated battery estimator. Balancing channels are requests in the model; no balancing hardware is present.

The S2065 connector size comes from compatible replacement-adapter listings, not a measurement of the individual notebook. The 19 V and 3.42 A are the user's reported adapter label values. A software profile cannot measure jack voltage, verify polarity, prove connector fit, perform a controlled physical load test or authorize connection to the notebook.

A physical product would require reviewed schematics, component selection, independent protections, fuse, thermal design, appropriate isolated measurement front ends, MCU firmware, calibration, fault-injection testing and qualified laboratory validation. Never connect an experimental output to the notebook.

## Tests
From repository root:
```bash
python3 -m unittest discover -s hardware-virtual -v
```
