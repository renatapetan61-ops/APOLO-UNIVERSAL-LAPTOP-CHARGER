#include "apolo_measurement_subsystem.h"
bool apolo_cn0548_ardz_check(const apolo_cn0548_ardz_state *s){return s&&s->sample_valid&&s->self_test_ok&&!s->overrange;}
bool apolo_adicup3029_strobe(apolo_adicup3029_state *s,bool board_ok){if(!s)return false;s->telemetry_ready=board_ok;if(board_ok)++s->sequence;return s->telemetry_ready;}
void apolo_adc16_latch(apolo_adc16_state *o,bool valid,int32_t v,int32_t i){if(!o)return;o->valid=valid;o->voltage_mv=valid?v:0;o->current_ma=valid?i:0;}
void apolo_voltage_evaluate(apolo_voltage_state *o,bool valid,int32_t v){if(!o)return;o->center_positive=valid&&v>100;o->center_negative=valid&&v< -100;o->nominal_19v_window=valid&&v>=18500&&v<=20500;}
void apolo_current_evaluate(apolo_current_state *o,bool valid,int32_t i){if(!o)return;o->sensor_range_ok=valid&&i>=-10000&&i<=10000;o->near_3420ma_test_point=valid&&i>=3386&&i<=3454;}
