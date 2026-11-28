#ifndef APOLO_MEASUREMENT_SUBSYSTEM_H
#define APOLO_MEASUREMENT_SUBSYSTEM_H
#include <stdbool.h>
#include <stdint.h>
typedef struct { bool sample_valid,self_test_ok,overrange; } apolo_cn0548_ardz_state;
typedef struct { uint32_t sequence; bool telemetry_ready; } apolo_adicup3029_state;
typedef struct { bool valid; int32_t voltage_mv,current_ma; } apolo_adc16_state;
typedef struct { bool center_positive,center_negative,nominal_19v_window; } apolo_voltage_state;
typedef struct { bool sensor_range_ok,near_3420ma_test_point; } apolo_current_state;
bool apolo_cn0548_ardz_check(const apolo_cn0548_ardz_state *s);
bool apolo_adicup3029_strobe(apolo_adicup3029_state *s,bool board_ok);
void apolo_adc16_latch(apolo_adc16_state *out,bool valid,int32_t voltage_mv,int32_t current_ma);
void apolo_voltage_evaluate(apolo_voltage_state *out,bool valid,int32_t voltage_mv);
void apolo_current_evaluate(apolo_current_state *out,bool valid,int32_t current_ma);
#endif
