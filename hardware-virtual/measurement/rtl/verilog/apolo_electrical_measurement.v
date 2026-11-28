module apolo_electrical_measurement_v(input wire clk,rst_n,sample_valid,input wire signed [31:0] adc_voltage_mv,input wire [31:0] current_ma,input wire instrument_self_test_ok,input wire input_overrange,output reg measurement_valid,center_positive,center_negative,voltage_in_positivo_range,current_in_positivo_range);
always @(posedge clk or negedge rst_n) begin
 if(!rst_n) begin measurement_valid<=0;center_positive<=0;center_negative<=0;voltage_in_positivo_range<=0;current_in_positivo_range<=0; end
 else begin
 measurement_valid<=sample_valid&&instrument_self_test_ok&&!input_overrange;
 center_positive<=sample_valid&&(adc_voltage_mv>0); center_negative<=sample_valid&&(adc_voltage_mv<0);
 voltage_in_positivo_range<=sample_valid&&(adc_voltage_mv>=18500)&&(adc_voltage_mv<=20500);
 current_in_positivo_range<=sample_valid&&(current_ma<=3420);
 end
end
endmodule
