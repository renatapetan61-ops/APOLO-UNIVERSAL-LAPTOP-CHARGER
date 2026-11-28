// APOLO digital interfaces for EVAL-CN0548-ARDZ and EVAL-ADICUP3029.
// Abstract board models only; no analog front end, ADC silicon, isolation or USB PHY.
module apolo_eval_cn0548_ardz(
 input logic adc_data_ready, adc_self_test_ok, adc_overrange,
 output logic measurement_ready, board_fault
);
 always_comb begin
   measurement_ready = adc_data_ready && adc_self_test_ok && !adc_overrange;
   board_fault = !adc_self_test_ok || adc_overrange;
 end
endmodule

module apolo_eval_adicup3029(
 input logic clk, reset_n, measurement_ready, uart_busy,
 output logic telemetry_request, bridge_fault
);
 always_ff @(posedge clk or negedge reset_n) begin
   if (!reset_n) begin telemetry_request <= 1'b0; bridge_fault <= 1'b0; end
   else begin
     telemetry_request <= measurement_ready && !uart_busy;
     bridge_fault <= measurement_ready && uart_busy;
   end
 end
endmodule