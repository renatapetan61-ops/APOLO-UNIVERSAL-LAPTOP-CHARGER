# CN0548 APOLO integration overlay (opt-in)

This directory is an integration overlay for the official
`projects/ADuCM3029_demo_cn0548/src/cn0548.c`; it does not replace ADI files.

## Verified upstream contract

The current upstream demo calls `platform_init()`, creates the ADuCM3029
SPI descriptor and AD7798 device, then starts `iio_app_run()`. The demo
does not expose an already-initialized `no_os_uart_desc` or
`no_os_timer_desc` to this application. Consequently this overlay does not
pretend those descriptors exist and does not initialize a second UART or timer.

The callback implementation accepts existing descriptors from board glue:
- `struct ad7799_dev *` from the official `ad7799_init()`;
- `struct no_os_uart_desc *` owned by the platform application;
- `struct no_os_timer_desc *` already initialized by the platform.

The UART callback is rejected unless the IIO transport is explicitly disabled.
Do not call it concurrently with `iio_app_run()` on the same UART. If IIO
must remain enabled, a separately designed and reviewed framed multiplexer
is required; this overlay does not provide one.

## Integration sequence

1. Keep the original `platform_init()`, SPI init parameters, AD7798 init
   parameters, pinmux and board revision unchanged.
2. In the application variant selected for APOLO, obtain the UART and timer
   descriptors from the BSP/application that owns them. Do not instantiate
   another UART on UART0.
3. Initialize `apolo_aducm3029_callbacks` with those descriptors and
   `iio_transport_disabled=true` only after the IIO transport has been
   removed from that build variant.
4. Synchronize wall-clock time from an approved external source and call
   `apolo_aducm3029_time_sync()`. The timer supplies elapsed monotonic time;
   it does not supply Unix epoch time.
5. Use `apolo_aducm3029_self_test`, `apolo_aducm3029_uart_write`, and
   `apolo_aducm3029_unix_time_ms` as the platform callbacks passed to the
   existing APOLO AD7798 adapter.
6. Preserve the CN0548 vendor initialization and do not enable power output.

## What is not claimed

This is source-level callback integration against the public no-OS UART,
timer and AD7798 APIs. It is not a complete CCES build, does not prove that
the CN0548 board revision exposes a spare UART/timer, and does not validate
the analog channel map, jumpers, calibration, isolation, protection or the
19 V / 3.42 A operating point.
