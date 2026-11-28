# APOLO Physical Measurement Interface — CN0548 development target

## Selected instrument

**Development target: Analog Devices EVAL-CN0548-ARDZ**, paired with **EVAL-ADICUP3029** as the USB-connected controller/bridge. This is a commercial isolated measurement reference platform, not a home-built analog front end.

Manufacturer references:
- https://www.analog.com/en/resources/reference-designs/circuits-from-the-lab/cn0548.html
- https://wiki.analog.com/resources/eval/user-guides/circuits-from-the-lab/cn0548

Published capabilities include galvanic isolation between measurement and host domains, 16-bit ADC, configurable bipolar voltage measurement (-40 V to +40 V in the 80 V span configuration), bidirectional current measurement (-10 A to +10 A), and SPI to the controller. The ADICUP3029 supplies the USB-connected controller path; firmware must bridge the measurement interface to the APOLO serial JSON protocol. CN0548 is not itself a native USB-serial JSON instrument.

This is a design selection, not a claim that the boards are purchased, connected, calibrated, or tested. Before procurement, verify availability, board revision, full user guide, terminal ratings, exact configuration, accuracy, isolation conditions, and driver/firmware support with the manufacturer. Bipolar voltage and bidirectional current configuration must follow the manufacturer's instructions and qualified engineering review.

## Physical chain

1. Rated and protected differential input fixture for the source under test.
2. CN0548 isolated analog front end, range selection, current-sense stage, ADC and reference.
3. Isolated digital interface to EVAL-ADICUP3029.
4. Controller firmware reads calibrated ADC data, checks self-test/overrange, increments sequence, timestamps each sample, and emits newline-delimited JSON over USB CDC/serial at 115200 baud.
5. Host Agent validates protocol, signed voltage/current bounds, polarity/sign consistency, timestamp freshness, and monotonic sequence.
6. Android displays instrument-reported telemetry; it never authorizes charging.

The controller firmware and serial bridge remain to be implemented against the actual board revision and ADI driver. The repository adapter is a protocol receiver, not an ADI driver.

## Polarity and current semantics

Voltage is signed differential voltage between connector contacts using a qualified fixture. Positive means center-positive only after the fixture's contact mapping is verified; negative means center-negative. Within ±0.10 V, polarity must be UNKNOWN. Connector mechanical fit is a separate gauge inspection and cannot be inferred from voltage.

Current is signed and bidirectional. CN0548's ±10 A range covers the adapter's 3.42 A nominal rating, but a reading below 3.42 A does not prove the supply can deliver 3.42 A. Sustained capability requires a separately rated electronic load, temperature monitoring, independent reference instruments, controlled procedure, and emergency cutoff.

## APOLO serial protocol

Set APOLO_METER_PORT after bridge firmware exists. One JSON object per line:
```json
{"protocol":"apolo-electrical-meter/1","data_origin":"PHYSICAL_INSTRUMENT","instrument_id":"cn0548-bridge-01","calibration_id":"calibration-record-01","sequence":1,"timestamp_unix":1790000000.0,"voltage_v":19.0,"current_a":0.0,"polarity":"CENTER_POSITIVE","connector_fit":"NOT_ASSESSED","self_test":true,"overrange":false}
```

The data_origin field is descriptive, not cryptographic authentication. The adapter explicitly reports sender authenticity and calibration as not independently verified. Production release must add device authentication, a trusted calibration-record registry, firmware identity/version, watchdog/fault behavior, and replay protection.

## HDL and software roles

Verilog, SystemVerilog, and VHDL process calibrated ADC sample words and validity/fault flags. C and C++ implement embedded decoding and protocol support. SystemC provides a system-level executable model. None of these languages creates the analog protection, isolation barrier, current sensor, ADC silicon, or physical fixture.

## Release gates

- [ ] Instrument and controller physically acquired; exact revisions recorded.
- [ ] Manufacturer documentation and configuration reviewed by a qualified engineer.
- [ ] Calibration compared against traceable reference voltage/current instruments.
- [ ] Signed voltage polarity validated in both directions with a safe controlled source.
- [ ] Current validated at multiple points, including near 3.42 A, with rated equipment.
- [ ] Isolation, protection, overrange, self-test, disconnect, stale-data, and watchdog behavior verified.
- [ ] Mechanical connector gauge inspected separately.
- [ ] 3.42 A sustained-load test completed with temperature and voltage-drop records.
- [ ] Device authentication and calibration registry implemented.
- [ ] Only after all gates pass may a separate compatibility review occur.

**Safety:** Do not connect the notebook, its DC jack, or an experimental supply to an unreviewed fixture. Do not connect raw FPGA/MCU/USB pins to the DC output. Do not short the adapter or improvise a shunt. Instrument ratings and isolation do not replace a reviewed fixture or safe test procedure.
