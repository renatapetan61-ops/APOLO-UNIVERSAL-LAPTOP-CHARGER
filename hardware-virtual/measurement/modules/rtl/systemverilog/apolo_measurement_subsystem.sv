// Digital reference subsystem for five APOLO measurement modules.
// Inputs are calibrated engineering units from the physical CN0548/AD7798 path.
// RTL does NOT implement analog protection, isolation, ADC silicon or USB PHY.
module apolo_cn0548_ardz(input logic sample_valid,self_test_ok,overrange,output logic board_sample_ok);
 assign board_sample_ok=sample_valid&&self_test_ok&&!overrange;
endmodule
module apolo_adicup3029_bridge(input logic clk,rst_n,board_sample_ok,output logic telemetry_strobe);
 always_ff @(posedge clk or negedge rst_n) if(!rst_n) telemetry_strobe<=1'b0; else telemetry_strobe<=board_sample_ok;
endmodule
module apolo_adc16_stage(input logic sample_ok,input logic signed [31:0] voltage_mv_in,current_ma_in,
 output logic sample_valid,output logic signed [31:0] voltage_mv,current_ma);
 always_comb begin sample_valid=sample_ok;voltage_mv=sample_ok?voltage_mv_in:32'sd0;current_ma=sample_ok?current_ma_in:32'sd0;end
endmodule
module apolo_voltage_module(input logic sample_valid,input logic signed [31:0] voltage_mv,
 output logic center_positive,center_negative,voltage_19v_window);
 assign center_positive=sample_valid&&(voltage_mv>100);
 assign center_negative=sample_valid&&(voltage_mv< -100);
 assign voltage_19v_window=sample_valid&&(voltage_mv>=18500)&&(voltage_mv<=20500);
endmodule
module apolo_current_module(input logic sample_valid,input logic signed [31:0] current_ma,
 output logic current_sensor_range_ok,near_3420ma_test_point);
 assign current_sensor_range_ok=sample_valid&&(current_ma>=-10000)&&(current_ma<=10000);
 // Test point only; not proof of 3.42 A continuous output capability.
 assign near_3420ma_test_point=sample_valid&&(current_ma>=3386)&&(current_ma<=3454);
endmodule
module apolo_measurement_subsystem(input logic clk,rst_n,sample_valid,self_test_ok,overrange,
 input logic signed [31:0] voltage_mv_in,current_ma_in,
 output logic telemetry_strobe,measurement_valid,center_positive,center_negative,
 voltage_19v_window,current_sensor_range_ok,near_3420ma_test_point);
 logic board_ok,adc_valid;logic signed [31:0] voltage_mv,current_ma;
 apolo_cn0548_ardz u_board(sample_valid,self_test_ok,overrange,board_ok);
 apolo_adicup3029_bridge u_bridge(clk,rst_n,board_ok,telemetry_strobe);
 apolo_adc16_stage u_adc(board_ok,voltage_mv_in,current_ma_in,adc_valid,voltage_mv,current_ma);
 apolo_voltage_module u_voltage(adc_valid,voltage_mv,center_positive,center_negative,voltage_19v_window);
 apolo_current_module u_current(adc_valid,current_ma,current_sensor_range_ok,near_3420ma_test_point);
 assign measurement_valid=adc_valid;
endmodule
