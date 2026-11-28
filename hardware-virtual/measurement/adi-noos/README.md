# APOLO adapter for the official ADI no-OS AD7798 driver

This integration layer is written against the public Analog Devices no-OS API in `drivers/adc/ad7799/ad7799.h` and the ADuCM3029 CN0548 reference application.

Official upstream sources:
- ADuCM3029 CN0548 demo: https://github.com/analogdevicesinc/EVAL-ADICUP3029/tree/main/projects/ADuCM3029_demo_cn0548
- Demo application: https://github.com/analogdevicesinc/EVAL-ADICUP3029/blob/main/projects/ADuCM3029_demo_cn0548/src/cn0548.c
- AD7798/AD7799 no-OS driver: https://github.com/analogdevicesinc/no-OS/tree/main/drivers/adc/ad7799

## What is connected

`apolo_cn0548_adi_adapter.c` consumes a `struct ad7799_dev *` that has already been initialized by the official ADI BSP/no-OS driver. It uses the upstream `ad7799_read_channel()` function for the selected channels, checks the AD7798 status error bit, and passes the ADC-scaled result to an explicitly supplied calibration callback. It then exposes the callback contract consumed by `apolo_cn0548_bridge_emit()`, which serializes APOLO JSON and writes it through the supplied UART callback.

The adapter does not own or initialize the SPI controller, pin mux, chip select, ADC mode, gain, reference voltage, unipolar/bipolar setting, channel map, CN0548 jumpers, or analog front-end scaling. These remain explicit platform/board configuration responsibilities.

## Why channel and calibration settings are mandatory

The upstream example source initializes the AD7798 using the ADI ADuCM3029 SPI platform operations and its own demo configuration. Its pinmux file and demo `main()` are board-specific. The APOLO adapter intentionally requires `channel_map_verified=true` and `calibration_verified=true`; it refuses to initialize otherwise. Channel IDs are supplied explicitly and there are no defaults. The calibration callback must use a documented, traceable calibration record for the actual board revision, jumper positions, analog mode, ADC gain/reference/precision and reference instruments. Demo multipliers must not be reused as calibration.

The UART and board self-test functions are also supplied by the platform integration. This repository does not invent a UART driver API or claim a flashable ADuCM3029 image.

## Build and license

The ADI driver is BSD-3-Clause. This adapter calls the driver's public API but does not copy its implementation. Build this directory inside a complete ADI no-OS/ADuCM3029 project so the real `ad7799.h`, `no_os_spi.h`, platform operations and BSP are available. The CI compile uses a small API-contract stub solely to check the adapter's C interface; it is not a substitute for building against the vendor SDK.

## Safety gate

No sample is publishable until board self-test, ADC identity, channel-map verification, calibration verification, range/status checks and UART/time platform callbacks all succeed. This software adapter does not prove galvanic isolation or the CN0548's simultaneous 19 V / 3.42 A capability. The vendor demo's documented paired modes do not cover that target operating point. Obtain written configuration confirmation from Analog Devices and qualified engineering review before applying voltage/current to the CN0548. Do not connect the notebook during characterization.
