#include "apolo_aducm3029_callbacks.h"
#include <string.h>

int apolo_cn0548_bsp_attach(
    apolo_cn0548_bsp_runtime *runtime,
    const apolo_cn0548_adi_config *board_config,
    struct no_os_uart_desc *existing_uart,
    struct no_os_timer_desc *existing_timer,
    bool iio_transport_disabled,
    uint64_t synchronized_unix_time_ms)
{
    apolo_cn0548_adi_config config;
    int rc;

    if (runtime == NULL || board_config == NULL ||
        board_config->adc == NULL || synchronized_unix_time_ms == 0U)
        return -1;

    memset(runtime, 0, sizeof(*runtime));
    rc = apolo_aducm3029_callbacks_init(&runtime->callbacks,
                                        board_config->adc,
                                        existing_uart,
                                        existing_timer,
                                        iio_transport_disabled);
    if (rc != 0)
        return -2;

    rc = apolo_aducm3029_time_sync(&runtime->callbacks,
                                   synchronized_unix_time_ms);
    if (rc != 0)
        return -3;

    config = *board_config;
    config.board_self_test = apolo_aducm3029_self_test;
    config.uart_write = apolo_aducm3029_uart_write;
    config.unix_time_ms = apolo_aducm3029_unix_time_ms;
    config.calibration_ctx = board_config->calibration_ctx != NULL ?
                             board_config->calibration_ctx :
                             board_config->platform_ctx;
    config.platform_ctx = &runtime->callbacks;

    rc = apolo_cn0548_adi_adapter_init(&runtime->adapter, &config);
    if (rc != 0) {
        memset(runtime, 0, sizeof(*runtime));
        return -4;
    }
    return 0;
}

apolo_adicup3029_ops *apolo_cn0548_bsp_bridge_ops(
    apolo_cn0548_bsp_runtime *runtime)
{
    if (runtime == NULL)
        return NULL;
    return apolo_cn0548_adi_bridge_ops(&runtime->adapter);
}
