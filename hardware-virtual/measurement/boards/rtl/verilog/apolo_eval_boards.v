// APOLO digital interfaces for EVAL-CN0548-ARDZ and EVAL-ADICUP3029.
// Abstract board models only; no analog front end, ADC silicon, isolation or USB PHY.
module apolo_eval_cn0548_ardz(
 input wire adc_data_ready, input wire adc_self_test_ok, input wire adc_overrange,
 output wire measurement_ready, output wire board_fault
);
 assign measurement_ready = adc_data_ready & adc_self_test_ok & ~adc_overrange;
 assign board_fault = ~adc_self_test_ok | adc_overrange;
endmodule

module apolo_eval_adicup3029(
 input wire clk, input wire reset_n, input wire measurement_ready,
 input wire uart_busy, output reg telemetry_request, output reg bridge_fault
);
 always @(posedge clk or negedge reset_n) begin
   if (!reset_n) begin telemetry_request <= 1'b0; bridge_fault <= 1'b0; end
   else begin
     telemetry_request <= measurement_ready & ~uart_busy;
     bridge_fault <= measurement_ready & uart_busy;
   end
 end
endmodule