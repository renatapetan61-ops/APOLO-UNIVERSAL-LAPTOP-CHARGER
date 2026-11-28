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

## Implemented callback runtime

`apolo_aducm3029_callbacks.c` now binds the official public no-OS calls:
- AD7798 ID register read (`AD7799_REG_ID`) and silicon ID nibble check;
- status register read and `AD7799_STAT_ERR` rejection;
- UART peripheral error check and `no_os_uart_write()` on the descriptor supplied by its current owner;
- `no_os_timer_get_elapsed_time_nsec()` for monotonic elapsed time;
- externally synchronized Unix epoch + monotonic delta for Unix milliseconds.

`apolo_cn0548_bsp_attach()` connects those callbacks to the existing
`apolo_cn0548_adi_adapter`. Calibration context is kept separate from the
BSP callback context so the existing traceable calibration function is not
silently given a different context pointer.

## cn0548.c hook status

`cn0548_apolo_hook.inc` and `apolo_cn0548_application.h` provide the
compile-time application hook. It is opt-in with
`APOLO_CN0548_APOLO_VARIANT`; the stock IIO path remains unchanged.

The official CN0548 `parameters.h` declares UART device 0, its IRQ and
115200 baud. The stock `cn0548.c` does not create/pass a UART descriptor or
timer descriptor to this adapter; it enters `iio_app_run()` instead.
Therefore a board/application glue implementation of
`apolo_cn0548_application_run()` must take ownership of the existing BSP
UART/timer resources and build a non-IIO variant before this hook can link.
Do not start IIO and APOLO JSON on the same UART. No timer ID, timer frequency,
pinmux or new UART initialization is guessed by this overlay.


## APOLO non-IIO application entry point

`apolo_cn0548_application.c` is the first non-IIO application entry point. It is compiled only when `APOLO_CN0548_DISABLE_IIO` is defined; otherwise compilation stops. The `cn0548.c` hook selects this entry point instead of `iio_app_run()` only in the APOLO build.

The application calls the BSP-owned provider declared in `apolo_cn0548_bsp_resources.h`: `apolo_cn0548_bsp_get_existing_resources()`. The selected BSP/application must implement this provider and return already initialized UART/timer descriptors, the verified adapter configuration and an externally synchronized Unix epoch. The provider must not create peripherals, reuse an IIO-owned UART, or guess channel/calibration data. If any resource or manifest field is missing, startup fails closed.

For this initial integration milestone, the application performs a board self-test and emits exactly one measurement frame. A continuous loop is intentionally not fabricated: the CN0548 BSP source available to this repository does not expose a verified scheduler/delay contract for this variant. The board application can add a periodic caller after its actual scheduler/timing API is confirmed.

The host CI compiles this variant against contract stubs only. This does not prove that the upstream CN0548 BSP provides the descriptors or that a CCES firmware image links. The BSP provider and full CCES build remain explicit integration gates. No power-control callback is present in this path.


## BSP resource ownership audit (2026-11-28)

The official CN0548 `cn0548.c` was inspected at ADI repository revision `4712f7c1a21237cabf0ed8bad030e4a752a79e63`. It calls `platform_init()`, initializes SPI and the AD7798, then enters `iio_app_run()`. It does not declare or pass an initialized no-OS UART or timer descriptor to the application. `parameters.h` defines UART device 0, the UART IRQ and 115200 baud, but those constants alone do not establish a live descriptor or ownership. It declares no timer ID.

ADI documents UART0 as the only ADuCM302x UART peripheral. The ADuCM3029 no-OS timer driver multiplexes logical descriptors over one hardware timer selected by the first initialization. Consequently, neither a second UART nor an assumed timer ID may be introduced as a shortcut. The detailed source audit and integration decision are in `BSP_RESOURCE_AUDIT.md`.

**Current blocker:** the CN0548 project does not expose the requested existing UART/timer descriptors in its checked-in application source. The BSP provider remains unimplemented until the actual CCES project can export descriptors with verified ownership/lifetime, or an explicitly reviewed port initializes them. The current contract must fail closed. No full CCES link/build or hardware validation is claimed.
