// Verilog-2005 digital reference model; not analog hardware.
module apolo_cn0548_ardz(input sample_valid,self_test_ok,overrange,output board_sample_ok);
 assign board_sample_ok=sample_valid&self_test_ok&~overrange;
endmodule
module apolo_adicup3029_bridge(input clk,rst_n,board_sample_ok,output reg telemetry_strobe);
 always @(posedge clk or negedge rst_n) if(!rst_n) telemetry_strobe<=1'b0; else telemetry_strobe<=board_sample_ok;
endmodule
module apolo_adc16_stage(input sample_ok,input signed [31:0] voltage_mv_in,current_ma_in,output sample_valid,output signed [31:0] voltage_mv,current_ma);
 assign sample_valid=sample_ok;assign voltage_mv=sample_ok?voltage_mv_in:32'sd0;assign current_ma=sample_ok?current_ma_in:32'sd0;
endmodule
module apolo_voltage_module(input sample_valid,input signed [31:0] voltage_mv,output center_positive,center_negative,voltage_19v_window);
 assign center_positive=sample_valid&&(voltage_mv>100);assign center_negative=sample_valid&&(voltage_mv< -100);
 assign voltage_19v_window=sample_valid&&(voltage_mv>=18500)&&(voltage_mv<=20500);
endmodule
module apolo_current_module(input sample_valid,input signed [31:0] current_ma,output current_sensor_range_ok,near_3420ma_test_point);
 assign current_sensor_range_ok=sample_valid&&(current_ma>=-10000)&&(current_ma<=10000);
 assign near_3420ma_test_point=sample_valid&&(current_ma>=3386)&&(current_ma<=3454);
endmodule
