#include "apolo_cn0548_application.h"
#include "apolo_cn0548_bsp_resources.h"
#include "../apolo_aducm3029_callbacks.h"
#include "../apolo_cn0548_bsp_attach.c"
#include "../../modules/firmware/c/apolo_cn0548_bridge.h"

/*
 * APOLO is a non-IIO build variant. A build that does not explicitly remove
 * the IIO UART transport is rejected at compile time.
 */
#if !defined(APOLO_CN0548_DISABLE_IIO)
#error "APOLO variant requires APOLO_CN0548_DISABLE_IIO; IIO and APOLO JSON cannot share UART"
#endif

int apolo_cn0548_application_run(struct ad7799_dev *initialized_adc)
{
    static apolo_cn0548_bsp_runtime runtime;
    static apolo_bridge_state bridge_state;
    apolo_cn0548_adi_config board_config = {0};
    struct no_os_uart_desc *uart = NULL;
    struct no_os_timer_desc *timer = NULL;
    apolo_adicup3029_ops *ops;
    uint64_t unix_epoch_ms = 0U;
    int rc;

    if (initialized_adc == NULL)
        return -1;

    /*
     * BSP-owned provider must return real, already initialized descriptors.
     * There is intentionally no fallback that creates a UART/timer.
     */
    rc = apolo_cn0548_bsp_get_existing_resources(
        initialized_adc, &uart, &timer, &board_config, &unix_epoch_ms);
    if (rc != 0 || uart == NULL || timer == NULL || unix_epoch_ms == 0U)
        return -2;

    if (board_config.adc != initialized_adc ||
        !board_config.channel_map_verified ||
        !board_config.calibration_verified ||
        board_config.instrument_id == NULL ||
        board_config.calibration_id == NULL ||
        board_config.calibrate == NULL)
        return -3;

    rc = apolo_cn0548_bsp_attach(&runtime, &board_config, uart, timer,
                                 true, unix_epoch_ms);
    if (rc != 0)
        return -4;

    ops = apolo_cn0548_bsp_bridge_ops(&runtime);
    if (ops == NULL || ops->self_test == NULL ||
        ops->self_test(ops->ctx) != 0)
        return -5;

    /*
     * First integration is deliberately single-frame: no guessed scheduler,
     * delay primitive, timer period, or continuous telemetry loop.
     * This path performs measurement/reporting only; it never controls power.
     */
    rc = apolo_cn0548_bridge_emit(ops, &bridge_state);
    return rc == 0 ? 0 : -6;
}
