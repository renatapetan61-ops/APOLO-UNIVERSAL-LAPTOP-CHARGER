# APOLO Electrical Measurement Interface

This module consumes real readings from a future external calibrated measurement instrument. HDL files process signed ADC samples; they are not sensors.

## Physical chain required
A qualified hardware design must provide a protected, rated differential voltage input, suitable isolation and attenuation, calibrated ADC/reference, current sensor or calibrated shunt/amplifier, self-test and overrange flags, and a separately rated electronic load with thermal management and emergency cutoff. Connector dimensions require a physical plug gauge/caliper inspection. Electrical polarity does not identify connector size.

Do not connect FPGA/MCU pins or phone/PC USB pins directly to the DC jack. Do not short the adapter, improvise a shunt, or use the notebook as a test load. A qualified electronics engineer must review the analog front end, isolation, fusing, creepage/clearance and load before any physical connection.

## Six language implementations
- rtl/verilog/apolo_electrical_measurement.v
- rtl/systemverilog/apolo_electrical_measurement.sv
- rtl/vhdl/apolo_electrical_measurement.vhd
- systemc/apolo_measurement_systemc.cpp
- firmware/c/apolo_measurement.c
- firmware/cpp/apolo_measurement.hpp

They decode signed calibrated ADC values, infer polarity sign and evaluate the 18.5–20.5 V window. The current threshold is a reference value, not a current-capacity test. Proving 3.42 A capability requires a controlled electronic-load test and monitoring voltage/current/temperature under load.

## Host Agent serial protocol
Set APOLO_METER_PORT to the future instrument's serial port and install pyserial. It must send one JSON object per line at 115200 baud:
{"protocol":"apolo-electrical-meter/1","data_origin":"PHYSICAL_INSTRUMENT","instrument_id":"unique-device-id","calibration_id":"calibration-certificate-id","sequence":1,"timestamp_unix":1790000000.0,"voltage_v":19.0,"current_a":0.0,"polarity":"CENTER_POSITIVE","connector_fit":"NOT_ASSESSED","self_test":true,"overrange":false}
This is an interface example, not a real measurement. Host Agent rejects synthetic, stale, uncalibrated or invalid samples.

GET /v1/electrical/measurement polls the configured instrument. Without it, the endpoint returns NO_VALID_MEASUREMENT and null readings. Charging remains disabled.
