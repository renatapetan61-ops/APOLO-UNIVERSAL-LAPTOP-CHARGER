library ieee; use ieee.std_logic_1164.all; use ieee.numeric_std.all;
entity apolo_electrical_measurement_vhdl is port(clk,rst_n,sample_valid:in std_logic; adc_voltage_mv:in signed(31 downto 0); current_ma:in unsigned(31 downto 0); instrument_self_test_ok,input_overrange:in std_logic; measurement_valid,center_positive,center_negative,voltage_in_positivo_range,current_in_positivo_range:out std_logic); end;
architecture rtl of apolo_electrical_measurement_vhdl is begin
process(clk,rst_n) begin
 if rst_n='0' then measurement_valid<='0';center_positive<='0';center_negative<='0';voltage_in_positivo_range<='0';current_in_positivo_range<='0';
 elsif rising_edge(clk) then
 measurement_valid<=sample_valid and instrument_self_test_ok and not input_overrange;
 if adc_voltage_mv>0 then center_positive<=sample_valid; else center_positive<='0'; end if;
 if adc_voltage_mv<0 then center_negative<=sample_valid; else center_negative<='0'; end if;
 if adc_voltage_mv>=to_signed(18500,32) and adc_voltage_mv<=to_signed(20500,32) then voltage_in_positivo_range<=sample_valid; else voltage_in_positivo_range<='0'; end if;
 if current_ma<=to_unsigned(3420,32) then current_in_positivo_range<=sample_valid; else current_in_positivo_range<='0'; end if;
 end if;
end process; end;
