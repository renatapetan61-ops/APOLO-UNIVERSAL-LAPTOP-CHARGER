#include "apolo_aducm3029_callbacks.h"
#include <assert.h>
#include <string.h>

static uint32_t mock_id = ID_AD7798;
static uint32_t mock_status = 0U;
static uint32_t mock_uart_errors = 0U;
static uint64_t mock_elapsed_ns = 1000000000ULL;
static int mock_timer_error = 0;
static int mock_uart_write_error = 0;
static uint32_t mock_write_len = 0U;

int32_t ad7799_read(struct ad7799_dev *dev, uint8_t reg, uint32_t *value)
{
    (void)dev;
    if (value == NULL) return -1;
    *value = reg == AD7799_REG_ID ? mock_id : mock_status;
    return 0;
}
int32_t ad7799_read_channel(struct ad7799_dev *dev, uint8_t ch, int32_t *value)
{ (void)dev; (void)ch; if (value) *value = 123; return value ? 0 : -1; }
uint32_t no_os_uart_get_errors(struct no_os_uart_desc *desc)
{ (void)desc; return mock_uart_errors; }
int32_t no_os_uart_write(struct no_os_uart_desc *desc, const uint8_t *data,
                         uint32_t len)
{ (void)desc; (void)data; mock_write_len = len; return mock_uart_write_error; }
int32_t no_os_timer_get_elapsed_time_nsec(struct no_os_timer_desc *desc,
                                           uint64_t *elapsed)
{ (void)desc; if (mock_timer_error) return -1; *elapsed = mock_elapsed_ns; return 0; }

static int mock_calibrate(void *ctx, apolo_channel channel, int32_t raw,
                          enum ad7799_precision precision, int32_t *out,
                          bool *overrange)
{
    (void)ctx; (void)channel; (void)precision;
    *out = raw; *overrange = false; return 0;
}

int main(void)
{
    struct ad7799_dev adc;
    struct no_os_uart_desc uart;
    struct no_os_timer_desc timer;
    apolo_aducm3029_callbacks cb;
    const char payload[] = "{}";
    memset(&adc, 0, sizeof(adc));
    adc.chip_type = ID_AD7798;
    assert(apolo_aducm3029_callbacks_init(&cb, &adc, &uart, &timer, false) == -2);
    assert(apolo_aducm3029_callbacks_init(&cb, &adc, &uart, &timer, true) == 0);
    assert(apolo_aducm3029_self_test(&cb) == -1); /* time not synchronized */
    assert(apolo_aducm3029_time_sync(&cb, 1800000000000ULL) == 0);
    assert(apolo_aducm3029_self_test(&cb) == 0);
    assert(apolo_aducm3029_unix_time_ms(&cb) == 1800000000000ULL);
    mock_elapsed_ns += 2500000000ULL;
    assert(apolo_aducm3029_unix_time_ms(&cb) == 1800000002500ULL);
    assert(apolo_aducm3029_uart_write(&cb, payload, 2U) == 0);
    assert(mock_write_len == 2U);
    mock_id = ID_AD7799;
    assert(apolo_aducm3029_self_test(&cb) == -4);
    mock_id = ID_AD7798;
    mock_status = AD7799_STAT_ERR;
    assert(apolo_aducm3029_self_test(&cb) == -6);
    mock_status = 0U;
    mock_uart_errors = 1U;
    assert(apolo_aducm3029_self_test(&cb) == -7);
    assert(apolo_aducm3029_uart_write(&cb, payload, 2U) == -2);
    mock_uart_errors = 0U;
    mock_timer_error = 1;
    assert(apolo_aducm3029_unix_time_ms(&cb) == 0U);
    assert(apolo_aducm3029_self_test(&cb) == -8);
    mock_timer_error = 0;
    mock_elapsed_ns = 0U;
    assert(apolo_aducm3029_unix_time_ms(&cb) == 0U);
    assert(apolo_aducm3029_uart_write(&cb, payload, 0U) == -1);

    {
        apolo_cn0548_bsp_runtime runtime;
        apolo_cn0548_adi_config board;
        memset(&board, 0, sizeof(board));
        adc.chip_type = ID_AD7798;
        board.adc = &adc;
        board.voltage_adc_channel = AD7799_CH_AIN1P_AIN1M;
        board.current_adc_channel = AD7799_CH_AIN2P_AIN2M;
        board.channel_map_verified = true;
        board.calibration_verified = true;
        board.instrument_id = "instrument-test";
        board.calibration_id = "calibration-test";
        board.calibrate = mock_calibrate;
        board.platform_ctx = &board;
        mock_elapsed_ns = 5000000000ULL;
        assert(apolo_cn0548_bsp_attach(&runtime, &board, &uart, &timer,
                                       true, 1800000000000ULL) == 0);
        assert(apolo_cn0548_bsp_bridge_ops(&runtime) != 0);
        assert(apolo_cn0548_bsp_bridge_ops(&runtime)->self_test(
                   apolo_cn0548_bsp_bridge_ops(&runtime)->ctx) == 0);
    }
    return 0;
}
