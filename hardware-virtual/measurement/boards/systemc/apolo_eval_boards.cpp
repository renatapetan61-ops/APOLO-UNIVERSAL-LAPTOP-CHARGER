// SystemC behavioral models of the two evaluation-board interfaces.
// These models do not implement physical ADC, analog protection, isolation or USB.
#include <systemc>
using namespace sc_core;

SC_MODULE(ApoloEvalCn0548Ardz) {
    sc_in<bool> adc_data_ready, adc_self_test_ok, adc_overrange;
    sc_out<bool> measurement_ready, board_fault;
    SC_CTOR(ApoloEvalCn0548Ardz) {
        SC_METHOD(evaluate);
        sensitive << adc_data_ready << adc_self_test_ok << adc_overrange;
    }
    void evaluate() {
        const bool ok = adc_data_ready.read() && adc_self_test_ok.read()
                        && !adc_overrange.read();
        measurement_ready.write(ok);
        board_fault.write(!adc_self_test_ok.read() || adc_overrange.read());
    }
};

SC_MODULE(ApoloEvalAdicup3029) {
    sc_in<bool> clk, reset_n, measurement_ready, uart_busy;
    sc_out<bool> telemetry_request, bridge_fault;
    SC_CTOR(ApoloEvalAdicup3029) {
        SC_METHOD(transfer);
        sensitive << clk.pos() << reset_n.neg();
    }
    void transfer() {
        if (!reset_n.read()) {
            telemetry_request.write(false);
            bridge_fault.write(false);
        } else {
            telemetry_request.write(measurement_ready.read() && !uart_busy.read());
            bridge_fault.write(measurement_ready.read() && uart_busy.read());
        }
    }
};