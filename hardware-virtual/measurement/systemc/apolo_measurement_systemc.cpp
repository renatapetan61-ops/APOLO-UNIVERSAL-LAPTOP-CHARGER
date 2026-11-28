#include <systemc>
using namespace sc_core;
using namespace sc_dt;
SC_MODULE(apolo_measurement_systemc){
 sc_in<bool> clk,rst_n,sample_valid,self_test_ok,overrange;
 sc_in<sc_int<32>> voltage_mv_signed; sc_in<sc_uint<32>> current_ma;
 sc_out<bool> valid,center_positive,center_negative,voltage_in_range,current_in_range;
 void process(){if(!rst_n.read()){valid=0;center_positive=0;center_negative=0;voltage_in_range=0;current_in_range=0;return;}
 bool ok=sample_valid.read()&&self_test_ok.read()&&!overrange.read();valid=ok;
 center_positive=ok&&voltage_mv_signed.read()>0;center_negative=ok&&voltage_mv_signed.read()<0;
 voltage_in_range=ok&&voltage_mv_signed.read()>=18500&&voltage_mv_signed.read()<=20500;
 current_in_range=ok&&current_ma.read()<=3420;}
 SC_CTOR(apolo_measurement_systemc){SC_METHOD(process);sensitive<<clk.pos()<<rst_n;}
};
