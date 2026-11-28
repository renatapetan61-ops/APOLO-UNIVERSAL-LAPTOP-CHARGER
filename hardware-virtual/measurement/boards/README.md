# APOLO — dedicated evaluation-board modules

This folder separates the digital/firmware interfaces for the two physical Analog Devices evaluation boards.

| Board | APOLO module | Implemented responsibilities |
|---|---|---|
| EVAL-CN0548-ARDZ | `apolo_eval_cn0548_ardz` / `EvalCn0548Ardz` | Gate sample availability on ADC-ready, self-test and overrange status; retrieve calibrated voltage/current through platform callbacks |
| EVAL-ADICUP3029 | `apolo_eval_adicup3029` / `EvalAdicup3029` | Forward an already-serialized APOLO frame through a UART callback and track successful transmissions |

## Language implementations

- Verilog: `rtl/verilog/apolo_eval_boards.v`
- SystemVerilog: `rtl/systemverilog/apolo_eval_boards.sv`
- VHDL: `rtl/vhdl/apolo_eval_boards.vhd`
- C: `firmware/c/apolo_eval_boards.h` and `.c`
- C++: `firmware/cpp/apolo_eval_boards.hpp`
- SystemC: `systemc/apolo_eval_boards.cpp`

The HDL and SystemC implementations are synthesizable/behavioral digital interface models, not reproductions of the board schematics. The C API is a portable hardware-abstraction layer: its callbacks still need to be connected to the official ADuCM3029 BSP, AD7798 driver, verified SPI configuration and the actual board UART.

## Hardware and safety boundary

These files do not create or emulate the physical LT1997-2, AD8418A, AD7798, LTM2886 isolation barrier, shunt, analog protection, ADuCM3029 silicon or USB interface. No GPIO/SPI pin mapping, jumper configuration, ADC gain, voltage/current scale or calibration coefficient is guessed here. Implement those only against the exact board revision and official Analog Devices documentation.

The CN0548 vendor demo documents paired modes of low-voltage/high-current (15 V / 9 A absolute maximum) and high-voltage/low-current (80 V / 1.5 A absolute maximum). The notebook target of 19 V / 3.42 A is not covered by either demo pair. Confirm a supported simultaneous configuration with Analog Devices and a qualified electrical engineer before connecting a source or load.

All measurement outputs must remain marked invalid on failed self-test, overrange, missing sample, driver error or UART failure. A passing software CI run confirms compilation only; it is not evidence of physical board operation, calibration, isolation, accuracy or safe power delivery. Do not connect the notebook during characterization.
