#pragma once
#include <cstdint>
namespace apolo {
struct Cn0548Ardz{bool sample_ok(bool v,bool t,bool o)const{return v&&t&&!o;}};
struct Adicup3029Bridge{std::uint32_t sequence{};bool next(bool ok){if(ok)++sequence;return ok;}};
struct Adc16Stage{bool valid{};std::int32_t voltage_mv{},current_ma{};void latch(bool ok,std::int32_t v,std::int32_t i){valid=ok;voltage_mv=ok?v:0;current_ma=ok?i:0;}};
struct VoltageModule{bool positive{},negative{},in_19v_window{};void evaluate(bool ok,std::int32_t v){positive=ok&&v>100;negative=ok&&v< -100;in_19v_window=ok&&v>=18500&&v<=20500;}};
struct CurrentModule{bool sensor_range_ok{},near_3420ma_test_point{};void evaluate(bool ok,std::int32_t i){sensor_range_ok=ok&&i>=-10000&&i<=10000;near_3420ma_test_point=ok&&i>=3386&&i<=3454;}};
}
