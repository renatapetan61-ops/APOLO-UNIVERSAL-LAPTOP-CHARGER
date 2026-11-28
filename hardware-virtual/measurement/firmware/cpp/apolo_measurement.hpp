#pragma once
#include <cstdint>
namespace apolo { struct AdcSample{std::int32_t voltage_mv_signed{};std::uint32_t current_ma{};bool sample_valid{},self_test_ok{},overrange{};};
struct MeasurementResult{bool valid{},center_positive{},center_negative{},voltage_in_range{},current_in_range{};};
inline MeasurementResult decode_measurement(const AdcSample&s){if(!s.sample_valid||!s.self_test_ok||s.overrange)return {};
return {true,s.voltage_mv_signed>0,s.voltage_mv_signed<0,s.voltage_mv_signed>=18500&&s.voltage_mv_signed<=20500,s.current_ma<=3420};}}
