#include "apolo_eval_boards.h"
#include <stddef.h>

int apolo_eval_cn0548_read(const apolo_eval_cn0548_ops *ops,
                           apolo_eval_sample *sample)
{
    int rc;
    if (ops == NULL || sample == NULL || ops->adc_data_ready == NULL ||
        ops->adc_self_test_ok == NULL || ops->adc_overrange == NULL ||
        ops->read_voltage_mv == NULL || ops->read_current_ma == NULL)
        return -1;

    sample->ready = false;
    sample->fault = true;
    sample->voltage_mv = 0;
    sample->current_ma = 0;

    if (!ops->adc_self_test_ok(ops->ctx) || ops->adc_overrange(ops->ctx))
        return -2;
    if (!ops->adc_data_ready(ops->ctx))
        return 1;

    rc = ops->read_voltage_mv(ops->ctx, &sample->voltage_mv);
    if (rc != 0) return -3;
    rc = ops->read_current_ma(ops->ctx, &sample->current_ma);
    if (rc != 0) return -4;

    sample->ready = true;
    sample->fault = false;
    return 0;
}

int apolo_eval_adicup3029_send(const apolo_eval_cn0548_ops *ops,
                               apolo_eval_adicup3029_state *state,
                               const uint8_t *frame, uint32_t length)
{
    if (ops == NULL || state == NULL || ops->uart_write == NULL ||
        frame == NULL || length == 0U)
        return -1;
    if (ops->uart_write(ops->ctx, frame, length) != 0)
        return -2;
    state->sequence++;
    state->initialized = true;
    return 0;
}