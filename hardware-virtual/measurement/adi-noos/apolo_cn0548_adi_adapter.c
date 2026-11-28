#include "apolo_cn0548_adi_adapter.h"
#include <stddef.h>
#include <string.h>

static int read_calibrated(void *ctx, apolo_channel channel,
                           int32_t *value, bool *overrange)
{
    apolo_cn0548_adi_adapter *a = (apolo_cn0548_adi_adapter *)ctx;
    uint8_t adc_channel;
    uint32_t status = 0;
    int32_t adc_scaled = 0;
    int32_t rc;

    if (a == NULL || value == NULL || overrange == NULL ||
        a->config.adc == NULL || a->config.calibrate == NULL)
        return -1;

    *value = 0;
    *overrange = true;

    if (a->config.adc->chip_type != ID_AD7798 ||
        !a->config.channel_map_verified || !a->config.calibration_verified)
        return -2;

    if (channel == APOLO_CH_VOLTAGE)
        adc_channel = a->config.voltage_adc_channel;
    else if (channel == APOLO_CH_CURRENT)
        adc_channel = a->config.current_adc_channel;
    else
        return -3;

    /* AD7798 exposes differential inputs AIN1, AIN2 and AIN3 in this driver. */
    if (adc_channel > AD7799_CH_AIN3P_AIN3M)
        return -4;

    rc = ad7799_read_channel(a->config.adc, adc_channel, &adc_scaled);
    if (rc != 0)
        return -5;

    rc = ad7799_read(a->config.adc, AD7799_REG_STAT, &status);
    if (rc != 0)
        return -6;
    if ((status & AD7799_STAT_ERR) != 0U)
        return -7;

    rc = a->config.calibrate(a->config.calibration_ctx != NULL ?
                             a->config.calibration_ctx : a->config.platform_ctx,
                             channel, adc_scaled,
                             a->config.adc->precision, value, overrange);
    if (rc != 0 || *overrange) {
        *value = 0;
        *overrange = true;
        return -8;
    }
    return 0;
}

static int self_test(void *ctx)
{
    apolo_cn0548_adi_adapter *a = (apolo_cn0548_adi_adapter *)ctx;
    if (a == NULL || a->config.adc == NULL ||
        a->config.board_self_test == NULL)
        return -1;
    if (a->config.adc->chip_type != ID_AD7798)
        return -2;
    return a->config.board_self_test(a->config.platform_ctx);
}

static int uart_write(void *ctx, const char *data, size_t len)
{
    apolo_cn0548_adi_adapter *a = (apolo_cn0548_adi_adapter *)ctx;
    if (a == NULL || a->config.uart_write == NULL)
        return -1;
    return a->config.uart_write(a->config.platform_ctx, data, len);
}

static uint64_t unix_time_ms(void *ctx)
{
    apolo_cn0548_adi_adapter *a = (apolo_cn0548_adi_adapter *)ctx;
    if (a == NULL || a->config.unix_time_ms == NULL)
        return 0U;
    return a->config.unix_time_ms(a->config.platform_ctx);
}

int apolo_cn0548_adi_adapter_init(apolo_cn0548_adi_adapter *adapter,
                                  const apolo_cn0548_adi_config *config)
{
    if (adapter == NULL || config == NULL || config->adc == NULL ||
        config->adc->chip_type != ID_AD7798 ||
        !config->channel_map_verified || !config->calibration_verified ||
        config->voltage_adc_channel > AD7799_CH_AIN3P_AIN3M ||
        config->current_adc_channel > AD7799_CH_AIN3P_AIN3M ||
        config->voltage_adc_channel == config->current_adc_channel ||
        config->board_self_test == NULL || config->calibrate == NULL ||
        config->uart_write == NULL || config->unix_time_ms == NULL ||
        config->instrument_id == NULL || config->calibration_id == NULL)
        return -1;

    memset(adapter, 0, sizeof(*adapter));
    adapter->config = *config;
    adapter->bridge_ops.read_calibrated = read_calibrated;
    adapter->bridge_ops.self_test = self_test;
    adapter->bridge_ops.uart_write = uart_write;
    adapter->bridge_ops.unix_time_ms = unix_time_ms;
    adapter->bridge_ops.ctx = adapter;
    adapter->bridge_ops.instrument_id = config->instrument_id;
    adapter->bridge_ops.calibration_id = config->calibration_id;
    return 0;
}

apolo_adicup3029_ops *apolo_cn0548_adi_bridge_ops(apolo_cn0548_adi_adapter *adapter)
{
    return adapter == NULL ? NULL : &adapter->bridge_ops;
}
