#include <stdint.h>
typedef struct { int32_t voltage_mv_signed; uint32_t current_ma; uint8_t sample_valid,self_test_ok,overrange; } apolo_adc_sample;
typedef struct { uint8_t valid,center_positive,center_negative,voltage_in_range,current_in_range; } apolo_measurement_result;
apolo_measurement_result apolo_decode_measurement(const apolo_adc_sample *s) {
 apolo_measurement_result r={0,0,0,0,0}; if(!s||!s->sample_valid||!s->self_test_ok||s->overrange)return r;
 r.valid=1;r.center_positive=s->voltage_mv_signed>0;r.center_negative=s->voltage_mv_signed<0;
 r.voltage_in_range=s->voltage_mv_signed>=18500&&s->voltage_mv_signed<=20500;r.current_in_range=s->current_ma<=3420;return r;
}
