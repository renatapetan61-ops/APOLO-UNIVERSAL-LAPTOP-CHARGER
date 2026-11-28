-- APOLO digital interfaces for EVAL-CN0548-ARDZ and EVAL-ADICUP3029.
-- Abstract board models only; not analog circuitry, ADC silicon, isolation or USB PHY.
library ieee;
use ieee.std_logic_1164.all;

entity apolo_eval_cn0548_ardz is
 port(adc_data_ready, adc_self_test_ok, adc_overrange : in std_logic;
      measurement_ready, board_fault : out std_logic);
end entity;
architecture rtl of apolo_eval_cn0548_ardz is
begin
 measurement_ready <= adc_data_ready and adc_self_test_ok and not adc_overrange;
 board_fault <= (not adc_self_test_ok) or adc_overrange;
end architecture;

library ieee;
use ieee.std_logic_1164.all;
entity apolo_eval_adicup3029 is
 port(clk, reset_n, measurement_ready, uart_busy : in std_logic;
      telemetry_request, bridge_fault : out std_logic);
end entity;
architecture rtl of apolo_eval_adicup3029 is
begin
 process(clk, reset_n)
 begin
   if reset_n = '0' then
     telemetry_request <= '0'; bridge_fault <= '0';
   elsif rising_edge(clk) then
     telemetry_request <= measurement_ready and not uart_busy;
     bridge_fault <= measurement_ready and uart_busy;
   end if;
 end process;
end architecture;