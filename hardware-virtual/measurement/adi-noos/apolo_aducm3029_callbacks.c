#include "apolo_aducm3029_callbacks.h"
#include <limits.h>
#include <stddef.h>
#include <string.h>

static int monotonic_ns(apolo_aducm3029_callbacks *cb, uint64_t *out)
{
    if (cb == NULL || cb->timer == NULL || out == NULL)
        return -1;
    return no_os_timer_get_elapsed_time_nsec(cb->timer, out) == 0 ? 0 : -2;
}

int apolo_aducm3029_callbacks_init(
    apolo_aducm3029_callbacks *cb,
    struct ad7799_dev *adc,
    struct no_os_uart_desc *uart,
    struct no_os_timer_desc *timer,
    bool iio_transport_disabled)
{
    if (cb == NULL || adc == NULL || uart == NULL || timer == NULL)
        return -1;

    memset(cb, 0, sizeof(*cb));
    cb->adc = adc;
    cb->uart = uart;
    cb->timer = timer;
    cb->iio_transport_disabled = iio_transport_disabled;

    /* Fail closed: the same UART cannot carry IIO and APOLO JSON concurrently. */
    if (!iio_transport_disabled)
        return -2;
    return 0;
}

int apolo_aducm3029_time_sync(apolo_aducm3029_callbacks *cb,
                              uint64_t unix_time_ms)
{
    uint64_t now_ns;
    if (cb == NULL || unix_time_ms == 0U)
        return -1;
    if (monotonic_ns(cb, &now_ns) != 0)
        return -2;

    cb->unix_epoch_ms = unix_time_ms;
    cb->monotonic_epoch_ns = now_ns;
    cb->epoch_is_synchronized = true;
    return 0;
}

int apolo_aducm3029_self_test(void *ctx)
{
    apolo_aducm3029_callbacks *cb = (apolo_aducm3029_callbacks *)ctx;
    uint32_t device_id = 0U;
    uint32_t status = 0U;
    uint64_t elapsed_ns = 0U;

    if (cb == NULL || cb->adc == NULL || cb->uart == NULL ||
        cb->timer == NULL || !cb->iio_transport_disabled ||
        !cb->epoch_is_synchronized)
        return -1;

    if (cb->adc->chip_type != ID_AD7798)
        return -2;
    if (ad7799_read(cb->adc, AD7799_REG_ID, &device_id) != 0)
        return -3;
    if ((device_id & AD7799_ID_MASK) != ID_AD7798)
        return -4;
    if (ad7799_read(cb->adc, AD7799_REG_STAT, &status) != 0)
        return -5;
    if ((status & AD7799_STAT_ERR) != 0U)
        return -6;

    /* no_os_uart_get_errors() returns zero only when no UART errors are present. */
    if (no_os_uart_get_errors(cb->uart) != 0U)
        return -7;
    if (monotonic_ns(cb, &elapsed_ns) != 0)
        return -8;
    if (elapsed_ns < cb->monotonic_epoch_ns)
        return -9;

    return 0;
}

int apolo_aducm3029_uart_write(void *ctx, const char *data, size_t len)
{
    apolo_aducm3029_callbacks *cb = (apolo_aducm3029_callbacks *)ctx;
    if (cb == NULL || cb->uart == NULL || data == NULL || len == 0U ||
        len > UINT32_MAX || !cb->iio_transport_disabled)
        return -1;
    if (no_os_uart_get_errors(cb->uart) != 0U)
        return -2;
    return no_os_uart_write(cb->uart, (const uint8_t *)data,
                            (uint32_t)len) == 0 ? 0 : -3;
}

uint64_t apolo_aducm3029_unix_time_ms(void *ctx)
{
    apolo_aducm3029_callbacks *cb = (apolo_aducm3029_callbacks *)ctx;
    uint64_t now_ns;
    uint64_t delta_ms;
    if (cb == NULL || !cb->epoch_is_synchronized ||
        monotonic_ns(cb, &now_ns) != 0 ||
        now_ns < cb->monotonic_epoch_ns)
        return 0U;

    delta_ms = (now_ns - cb->monotonic_epoch_ns) / 1000000ULL;
    if (delta_ms > UINT64_MAX - cb->unix_epoch_ms)
        return 0U;
    return cb->unix_epoch_ms + delta_ms;
}

