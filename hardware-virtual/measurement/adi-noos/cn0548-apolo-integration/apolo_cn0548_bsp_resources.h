#ifndef APOLO_CN0548_BSP_RESOURCES_H
#define APOLO_CN0548_BSP_RESOURCES_H

#include <stdint.h>
#include "ad7799.h"
#include "no_os_uart.h"
#include "no_os_timer.h"
#include "../apolo_cn0548_adi_adapter.h"

#ifdef __cplusplus
extern "C" {
#endif

/*
 * Implement this function in the selected ADuCM3029 BSP application variant.
 * Return ONLY descriptors already initialized and owned by that BSP/application.
 * Do not initialize peripherals here and do not return the IIO-owned UART.
 *
 * board_config must contain the verified channel map, traceable calibration
 * callback/context, instrument ID and calibration ID. unix_epoch_ms must
 * come from an approved external time source; the timer is monotonic only.
 */
int apolo_cn0548_bsp_get_existing_resources(
    struct ad7799_dev *initialized_adc,
    struct no_os_uart_desc **existing_uart,
    struct no_os_timer_desc **existing_timer,
    apolo_cn0548_adi_config *verified_board_config,
    uint64_t *synchronized_unix_epoch_ms);

#ifdef __cplusplus
}
#endif
#endif
