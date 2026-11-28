"""Serial adapter for an external, isolated electrical measurement instrument.

The adapter validates telemetry shape and freshness. A JSON provenance field is
not cryptographic proof that the sender is genuine; charging stays inhibited.
"""
from __future__ import annotations
import json, os, time
from dataclasses import dataclass
from typing import Any
MAX_AGE_S=3.0
MAX_VOLTAGE_ABS_V=40.0
MAX_CURRENT_ABS_A=10.0
POLARITY_DEADBAND_V=0.10
@dataclass
class MeasurementState:
    sample: dict[str,Any] | None = None
    error: str = "NO_INSTRUMENT_CONFIGURED"
class PhysicalMeasurementAdapter:
    def __init__(self, port=None, baudrate=115200):
        self.port=port if port is not None else os.getenv("APOLO_METER_PORT")
        self.baudrate=baudrate; self.state=MeasurementState(); self._serial=None
    def _connect(self):
        if not self.port:
            self.state.error="NO_INSTRUMENT_CONFIGURED"; return False
        if self._serial is None:
            try:
                import serial
                self._serial=serial.Serial(self.port,self.baudrate,timeout=0.25)
            except Exception as exc:
                self.state.error="INSTRUMENT_UNAVAILABLE: "+str(exc)[:180]; return False
        return True
    @staticmethod
    def validate(s):
        if not isinstance(s,dict): raise ValueError("SAMPLE_MUST_BE_JSON_OBJECT")
        if s.get("protocol")!="apolo-electrical-meter/1": raise ValueError("UNSUPPORTED_METER_PROTOCOL")
        if s.get("data_origin")!="PHYSICAL_INSTRUMENT": raise ValueError("SYNTHETIC_OR_UNTRUSTED_SAMPLE_REJECTED")
        if not s.get("instrument_id") or not s.get("calibration_id"): raise ValueError("MISSING_INSTRUMENT_OR_CALIBRATION_ID")
        if s.get("self_test") is not True or s.get("overrange") is not False: raise ValueError("INSTRUMENT_SELF_TEST_OR_RANGE_INVALID")
        v,i,t=s.get("voltage_v"),s.get("current_a"),s.get("timestamp_unix")
        for name,value in (("voltage_v",v),("current_a",i),("timestamp_unix",t)):
            if isinstance(value,bool) or not isinstance(value,(int,float)): raise ValueError("INVALID_"+name.upper())
        if abs(v)>MAX_VOLTAGE_ABS_V: raise ValueError("VOLTAGE_OUT_OF_RANGE")
        if abs(i)>MAX_CURRENT_ABS_A: raise ValueError("CURRENT_OUT_OF_RANGE")
        p=s.get("polarity")
        if p not in ("CENTER_POSITIVE","CENTER_NEGATIVE","UNKNOWN"): raise ValueError("INVALID_POLARITY_ENUM")
        if v>POLARITY_DEADBAND_V and p!="CENTER_POSITIVE": raise ValueError("POLARITY_DOES_NOT_MATCH_SIGNED_VOLTAGE")
        if v<-POLARITY_DEADBAND_V and p!="CENTER_NEGATIVE": raise ValueError("POLARITY_DOES_NOT_MATCH_SIGNED_VOLTAGE")
        if abs(v)<=POLARITY_DEADBAND_V and p!="UNKNOWN": raise ValueError("POLARITY_MUST_BE_UNKNOWN_NEAR_ZERO")
        fit=s.get("connector_fit")
        if fit not in ("PASS","FAIL","NOT_ASSESSED"): raise ValueError("INVALID_CONNECTOR_ASSESSMENT")
        if abs(time.time()-t)>MAX_AGE_S: raise ValueError("STALE_OR_INVALID_SAMPLE")
        seq=s.get("sequence")
        if isinstance(seq,bool) or not isinstance(seq,int) or seq<0: raise ValueError("INVALID_SEQUENCE")
        return {"protocol":s["protocol"],"data_origin":"PHYSICAL_INSTRUMENT","instrument_id":s["instrument_id"],
          "calibration_id":s["calibration_id"],"sequence":seq,"timestamp_unix":t,"voltage_v":float(v),
          "current_a":float(i),"polarity":p,"connector_fit":fit,"self_test":True,"overrange":False,
          "measurement_status":"INSTRUMENT_REPORTED_SAMPLE","provenance_cryptographically_verified":False,
          "charging_authorized":False,"note":"Instrument-reported telemetry; sender authenticity and calibration certificate are not independently verified. Does not certify sustained 3.42 A capability or connector fit."}
    def poll(self):
        if not self._connect(): return self.snapshot()
        try:
            raw=self._serial.readline()
            if not raw: self.state.error="NO_FRESH_SAMPLE"; return self.snapshot()
            sample=self.validate(json.loads(raw.decode("utf-8")))
            prev=self.state.sample
            if prev and sample["instrument_id"]==prev["instrument_id"] and sample["sequence"]<=prev["sequence"]:
                raise ValueError("NON_MONOTONIC_SEQUENCE")
            self.state.sample=sample; self.state.error=""
        except Exception as exc: self.state.error="INVALID_OR_UNAVAILABLE_SAMPLE: "+str(exc)[:180]
        return self.snapshot()
    def snapshot(self):
        s=self.state.sample
        if s and time.time()-s["timestamp_unix"]<=MAX_AGE_S:
            return {"status":"INSTRUMENT_REPORTED","measurement":s,"error":None,"charging_authorized":False}
        return {"status":"NO_VALID_MEASUREMENT","measurement":None,"error":self.state.error or "STALE_SAMPLE",
          "dc_jack_voltage_v":None,"dc_jack_current_a":None,"dc_jack_polarity":"UNMEASURED","charging_authorized":False}
METER=PhysicalMeasurementAdapter()
