#ifndef APOLO_CN0548_ADI_ADAPTER_H
#define APOLO_CN0548_ADI_ADAPTER_H
#include <stdbool.h>
#include <stdint.h>
#include "ad7799.h"
#include "../modules/firmware/c/apolo_cn0548_bridge.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef int (*apolo_adi_board_self_test_fn)(void *ctx);
typedef int (*apolo_adi_calibrate_fn)(void *ctx, apolo_channel channel,
                                      int32_t adc_scaled,
                                      enum ad7799_precision precision,
                                      int32_t *engineering_milli_units,
                                      bool *overrange);
typedef int (*apolo_adi_uart_write_fn)(void *ctx, const char *data, size_t len);
typedef uint64_t (*apolo_adi_unix_time_ms_fn)(void *ctx);

typedef struct {
    struct ad7799_dev *adc; /* Must be initialized by ADI's official no-OS BSP. */
    uint8_t voltage_adc_channel;
    uint8_t current_adc_channel;
    bool channel_map_verified;
    bool calibration_verified;
    const char *instrument_id;
    const char *calibration_id;
    apolo_adi_board_self_test_fn board_self_test;
    apolo_adi_calibrate_fn calibrate;
    apolo_adi_uart_write_fn uart_write;
    apolo_adi_unix_time_ms_fn unix_time_ms;
    void *platform_ctx; /* Platform callbacks context. */
    void *calibration_ctx; /* Optional separate calibration-record context. */
} apolo_cn0548_adi_config;

typedef struct {
    apolo_cn0548_adi_config config;
    apolo_adicup3029_ops bridge_ops;
} apolo_cn0548_adi_adapter;

/*
 * Bind an already initialized AD7798 device to APOLO.
 * This function deliberately does NOT initialize SPI, select channels,
 * configure gain/polarity/reference, or set CN0548 jumpers.
 * Call only after board revision, channel map, analog mode and calibration
 * have been independently verified and recorded.
 */
int apolo_cn0548_adi_adapter_init(apolo_cn0548_adi_adapter *adapter,
                                  const apolo_cn0548_adi_config *config);
apolo_adicup3029_ops *apolo_cn0548_adi_bridge_ops(apolo_cn0548_adi_adapter *adapter);

#ifdef __cplusplus
}
#endif
#endif
