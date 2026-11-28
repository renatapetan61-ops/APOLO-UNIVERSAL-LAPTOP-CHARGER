# CN0548 BSP resource ownership audit

Audit target: Analog Devices EVAL-ADICUP3029 repository, commit
`4712f7c1a21237cabf0ed8bad030e4a752a79e63`.

## Findings from the checked-in CN0548 application

The official `projects/ADuCM3029_demo_cn0548/src/cn0548.c` does the following:

1. Calls `platform_init()`.
2. Creates a no-OS SPI initialization structure for SPI device 0 / chip select 1.
3. Initializes the AD7798 using `ad7799_init()`.
4. Creates an IIO device wrapper.
5. Transfers control to `iio_app_run()`.

That source does **not** declare or initialize a `struct no_os_uart_desc *`,
a `struct no_os_timer_desc *`, nor does it pass either descriptor to the
application. The CN0548 `parameters.h` defines `UART_DEVICE_ID=0`,
`UART_IRQ_ID=ADUCM_UART_INT_ID`, and `UART_BAUDRATE=115200`; these are
configuration constants, not an initialized UART descriptor or proof of
ownership. The CN0548 source does not define a timer ID or timer descriptor.

## Peripheral constraints confirmed from ADI no-OS documentation

- ADuCM302x exposes UART0 as its available UART peripheral
  (`NO_OS_NUM_UART_DEVICES=1`). Do not create a second UART instance or
  assume the CN0548 IIO transport leaves it available while IIO is running.
- The ADuCM3029 no-OS timer driver creates descriptor instances over one
  hardware timer. The hardware timer selection comes from the first timer
  init parameter; subsequent instances share that selected hardware timer.
  Therefore a new timer must not be initialized until the CN0548 BSP's current
  timer ownership and ID are established.
- The ADI `iio_aducm3029` project's `serial_print` and `iio` variants are
  separate example build variants. This does not establish that the CN0548
  project already exports their UART descriptor.

## Integration decision

The requested "reuse already initialized BSP UART and timer" provider cannot
yet be implemented from the checked-in CN0548 application source: no such
descriptors are exposed there. Guessing that `UART_DEVICE_ID=0` is enough,
borrowing the IIO internal transport, or choosing a timer ID from a different
example would be unsafe and would not prove resource ownership.

The current `apolo_cn0548_bsp_get_existing_resources()` declaration remains
an explicit BSP integration contract. The selected CCES project must either:

1. expose its already initialized, non-IIO UART and timer descriptors through
   that provider, with documented ownership and lifetime; or
2. be deliberately ported to initialize those peripherals through ADI no-OS
   drivers, using the exact CN0548 board configuration and a reviewed timer ID.

Option 2 is a new peripheral initialization change, not reuse of existing BSP
descriptors, and must not be silently substituted for option 1.

Until one option is supported by the actual CCES project sources, the provider
must fail closed and the firmware must not be represented as link-ready.

## Time source

The timer is monotonic elapsed time, not Unix wall-clock time. The Unix epoch
must be synchronized by a separately approved source and passed to the
application. No wall-clock source is present in the checked-in CN0548
application entry point.

## Validation boundary

CI with host stubs proves only the adapter's compile-time contract. It does
not prove the CCES BSP exports these resources, that the firmware links, or
that the UART/timer are operational on EVAL-ADICUP3029 hardware.
