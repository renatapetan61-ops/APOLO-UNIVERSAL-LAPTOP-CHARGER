library ieee; use ieee.std_logic_1164.all; use ieee.numeric_std.all;
entity apolo_cn0548_ardz is port(sample_valid,self_test_ok,overrange:in std_logic;board_sample_ok:out std_logic);end;
architecture rtl of apolo_cn0548_ardz is begin board_sample_ok<=sample_valid and self_test_ok and not overrange;end;
library ieee; use ieee.std_logic_1164.all;
entity apolo_adicup3029_bridge is port(clk,rst_n,board_sample_ok:in std_logic;telemetry_strobe:out std_logic);end;
library ieee; use ieee.std_logic_1164.all;
architecture rtl of apolo_adicup3029_bridge is begin process(clk,rst_n) begin if rst_n='0' then telemetry_strobe<='0';elsif rising_edge(clk) then telemetry_strobe<=board_sample_ok;end if;end process;end;
library ieee; use ieee.std_logic_1164.all; use ieee.numeric_std.all;
entity apolo_adc16_stage is port(sample_ok:in std_logic;voltage_mv_in,current_ma_in:in signed(31 downto 0);sample_valid:out std_logic;voltage_mv,current_ma:out signed(31 downto 0));end;
library ieee; use ieee.std_logic_1164.all; use ieee.numeric_std.all;
architecture rtl of apolo_adc16_stage is begin sample_valid<=sample_ok;voltage_mv<=voltage_mv_in when sample_ok='1' else (others=>'0');current_ma<=current_ma_in when sample_ok='1' else (others=>'0');end;
library ieee; use ieee.std_logic_1164.all; use ieee.numeric_std.all;
entity apolo_voltage_module is port(sample_valid:in std_logic;voltage_mv:in signed(31 downto 0);center_positive,center_negative,voltage_19v_window:out std_logic);end;
library ieee; use ieee.std_logic_1164.all; use ieee.numeric_std.all;
architecture rtl of apolo_voltage_module is begin
 center_positive<='1' when sample_valid='1' and voltage_mv>to_signed(100,32) else '0';
 center_negative<='1' when sample_valid='1' and voltage_mv<to_signed(-100,32) else '0';
 voltage_19v_window<='1' when sample_valid='1' and voltage_mv>=to_signed(18500,32) and voltage_mv<=to_signed(20500,32) else '0';
end;
library ieee; use ieee.std_logic_1164.all; use ieee.numeric_std.all;
entity apolo_current_module is port(sample_valid:in std_logic;current_ma:in signed(31 downto 0);current_sensor_range_ok,near_3420ma_test_point:out std_logic);end;
library ieee; use ieee.std_logic_1164.all; use ieee.numeric_std.all;
architecture rtl of apolo_current_module is begin
 current_sensor_range_ok<='1' when sample_valid='1' and current_ma>=to_signed(-10000,32) and current_ma<=to_signed(10000,32) else '0';
 near_3420ma_test_point<='1' when sample_valid='1' and current_ma>=to_signed(3386,32) and current_ma<=to_signed(3454,32) else '0';
end;
