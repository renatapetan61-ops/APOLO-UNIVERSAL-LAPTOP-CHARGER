#ifndef APOLO_ADUCM3029_CALLBACKS_H
#define APOLO_ADUCM3029_CALLBACKS_H

#include <stdbool.h>
#include <stdint.h>
#include "ad7799.h"
#include "no_os_uart.h"
#include "no_os_timer.h"
#include "apolo_cn0548_adi_adapter.h"
#include "../modules/firmware/c/apolo_cn0548_bridge.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Bind only descriptors already initialized and owned by the official BSP.
 * This module never initializes UART, timer, SPI, pinmux, or the AD7798.
 */
typedef struct {
    struct ad7799_dev *adc;
    struct no_os_uart_desc *uart;
    struct no_os_timer_desc *timer;
    bool iio_transport_disabled;
    bool epoch_is_synchronized;
    uint64_t unix_epoch_ms;
    uint64_t monotonic_epoch_ns;
} apolo_aducm3029_callbacks;

int apolo_aducm3029_callbacks_init(
    apolo_aducm3029_callbacks *callbacks,
    struct ad7799_dev *adc,
    struct no_os_uart_desc *existing_uart,
    struct no_os_timer_desc *existing_timer,
    bool iio_transport_disabled);

/* Call only after an authenticated/validated time source sets Unix time. */
int apolo_aducm3029_time_sync(apolo_aducm3029_callbacks *callbacks,
                              uint64_t unix_time_ms);

typedef struct {
    apolo_aducm3029_callbacks callbacks;
    apolo_cn0548_adi_adapter adapter;
} apolo_cn0548_bsp_runtime;

/*
 * Call after ADI has initialized the AD7798 and the application supplies
 * existing UART/timer descriptors plus a verified board/calibration manifest.
 * IIO must not own the UART during APOLO JSON transmission.
 */
int apolo_cn0548_bsp_attach(
    apolo_cn0548_bsp_runtime *runtime,
    const apolo_cn0548_adi_config *verified_board_config,
    struct no_os_uart_desc *existing_uart,
    struct no_os_timer_desc *existing_timer,
    bool iio_transport_disabled,
    uint64_t synchronized_unix_time_ms);

apolo_adicup3029_ops *apolo_cn0548_bsp_bridge_ops(
    apolo_cn0548_bsp_runtime *runtime);

int apolo_aducm3029_self_test(void *ctx);
int apolo_aducm3029_uart_write(void *ctx, const char *data, size_t len);
uint64_t apolo_aducm3029_unix_time_ms(void *ctx);

#ifdef __cplusplus
}
#endif
#endif
