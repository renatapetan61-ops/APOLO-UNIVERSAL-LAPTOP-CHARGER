# APOLO — five-module measurement subsystem

This directory defines the digital/firmware side of five modules in the six requested languages.

| Module | Responsibility | Physical implementation |
|---|---|---|
| EVAL-CN0548-ARDZ | isolated analog measurement board interface | commercial ADI board: LT1997-2, AD8418A, AD7798, LTM2886 and references |
| EVAL-ADICUP3029 | host MCU / USB serial bridge | commercial ADuCM3029 board |
| ADC | normalized calibrated sample handoff | AD7798 16-bit ADC on CN0548 |
| Voltage | signed voltage, polarity and nominal 19 V window | CN0548 voltage front end and ADC channel |
| Current | signed current and sensor-range/test-point flags | CN0548 shunt, AD8418A and ADC channel |

## Important boundary

Verilog/SystemVerilog/VHDL and SystemC are digital models of the processing path. They do not synthesize the CN0548 analog circuitry, ADC silicon, isolation barrier, current shunt or USB PHY. The C firmware is a portable bridge layer with explicit platform hooks; it is not yet a flashable ADuCM3029 image. Bind it to the Analog Devices ADuCM3029 BSP and official AD779x driver, then build with the vendor-supported toolchain.

The bridge expects calibrated millivolt/milliamp readings from the ADI acquisition driver. It intentionally does not guess AD7798 register setup, board jumper settings or MCU pin mapping. Use the official CN0548 user guide, schematics and firmware package for the exact board revision.

## Semantics

- Voltage polarity is inferred only from signed calibrated differential voltage: above +100 mV = CENTER_POSITIVE, below -100 mV = CENTER_NEGATIVE, otherwise UNKNOWN. The fixture contact mapping must be verified separately.
- 18.5–20.5 V is only a nominal 19 V evaluation window; it does not certify compatibility.
- Current sensor range is ±10 A. The near-3.42 A test-point flag is a ±1% observation window for a controlled load test only. It does not establish continuous power capability, adapter rating or a safe load.
- Connector fit remains NOT_ASSESSED in firmware and requires a separate mechanical gauge.
- The data_origin field is descriptive, not cryptographic authentication. Production needs authenticated device identity, trusted calibration records, replay protection, watchdog and fault handling.

## Required lab equipment and release gates

Acquire EVAL-CN0548-ARDZ and EVAL-ADICUP3029 from Analog Devices or an authorized distributor. Also required: traceably calibrated DMM, calibrated current reference, programmable current-limited DC source, appropriately rated electronic load, temperature probes/thermal camera and a reviewed protected fixture. Validate at low energy first under qualified supervision. Do not connect the notebook during characterization. Never short an adapter or improvise a shunt.

The vendor reference design documents a ±10 A bidirectional current range, selectable voltage range, 16-bit ADC and galvanic isolation. Its user guide also lists absolute maximum input ratings; those are not normal operating targets. Follow the manufacturer's current manual and configuration tables.

A passing CI run validates source compilation only, not hardware, calibration, isolation, USB serial or accuracy.


## ADI firmware integration discovered during source investigation

The official ADI demo is available at:
- https://github.com/analogdevicesinc/EVAL-ADICUP3029/tree/main/projects/ADuCM3029_demo_cn0548
- ADI no-OS AD7798/AD7799 driver: https://github.com/analogdevicesinc/no-OS/tree/main/drivers/adc/ad7799

The reference application initializes AD7798 in SPI mode 3 at 1 MHz, with chip select 1, and exposes an IIO interface over the ADICUP3029 serial port at 115200 baud. The vendor Python example reads voltage from ADC channel 2 and current from channel 0. It uses voltage multipliers 0.004 (low-voltage/high-current demo mode) or 0.02 (high-voltage/low-current demo mode), and current multiplier 0.005. These factors are demo configuration values, not a traceable calibration certificate. The APOLO bridge must not blindly reuse them: first verify jumper configuration, board revision, ADC mode, reference, gain and channel wiring, then calibrate against reference instruments.

**Critical simultaneous-range gate:** the vendor example labels its demo modes as low-voltage/high-current (absolute max 15 V, 9 A) and high-voltage/low-current (absolute max 80 V, 1.5 A). The notebook adapter's nominal 19 V / 3.42 A operating point does not fit either published demo-mode pair. Although the board documentation separately lists configurable voltage and current ranges, the exact simultaneous 19 V and 3.42 A configuration must be confirmed with ADI documentation/support and an electrical engineer before connecting any source or load. Treat CN0548 as a candidate instrument, not yet approved for this test point.

The current C bridge file is a portable JSON serialization layer. Its callbacks must be bound to the official ADI acquisition path and to a verified engineering-unit conversion. It is not a replacement for the vendor BSP, IIO transport, or calibration procedure.
