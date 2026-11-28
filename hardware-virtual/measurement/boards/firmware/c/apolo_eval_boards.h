#ifndef APOLO_EVAL_BOARDS_H
#define APOLO_EVAL_BOARDS_H
#include <stdbool.h>
#include <stdint.h>

/* Platform callbacks must be implemented using the official ADI BSP/driver. */
typedef struct {
    bool (*adc_data_ready)(void *ctx);
    bool (*adc_self_test_ok)(void *ctx);
    bool (*adc_overrange)(void *ctx);
    int (*read_voltage_mv)(void *ctx, int32_t *value);
    int (*read_current_ma)(void *ctx, int32_t *value);
    int (*uart_write)(void *ctx, const uint8_t *data, uint32_t length);
    void *ctx;
} apolo_eval_cn0548_ops;

typedef struct {
    uint32_t sequence;
    bool initialized;
} apolo_eval_adicup3029_state;

typedef struct {
    bool ready;
    bool fault;
    int32_t voltage_mv;
    int32_t current_ma;
    uint32_t sequence;
} apolo_eval_sample;

/* EVAL-CN0548-ARDZ: guarded acquisition through supplied driver callbacks. */
int apolo_eval_cn0548_read(const apolo_eval_cn0548_ops *ops,
                           apolo_eval_sample *sample);
/* EVAL-ADICUP3029: forwards a pre-serialized APOLO frame through UART callback. */
int apolo_eval_adicup3029_send(const apolo_eval_cn0548_ops *ops,
                               apolo_eval_adicup3029_state *state,
                               const uint8_t *frame, uint32_t length);
#endif