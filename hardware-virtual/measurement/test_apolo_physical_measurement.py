import time
import unittest
try:
    from .apolo_physical_measurement import PhysicalMeasurementAdapter
except ImportError:  # unittest discover -s hardware-virtual/measurement
    from apolo_physical_measurement import PhysicalMeasurementAdapter
class PhysicalMeasurementTests(unittest.TestCase):
    def sample(self, **updates):
        data={"protocol":"apolo-electrical-meter/1","data_origin":"PHYSICAL_INSTRUMENT",
          "instrument_id":"cn0548-bridge-01","calibration_id":"calibration-record-01","sequence":1,
          "timestamp_unix":time.time(),"voltage_v":19.0,"current_a":0.0,"polarity":"CENTER_POSITIVE",
          "connector_fit":"NOT_ASSESSED","self_test":True,"overrange":False}
        data.update(updates); return data
    def test_accepts_positive_signed_sample(self):
        r=PhysicalMeasurementAdapter.validate(self.sample())
        self.assertEqual(r["measurement_status"],"INSTRUMENT_REPORTED_SAMPLE")
        self.assertFalse(r["provenance_cryptographically_verified"]); self.assertFalse(r["charging_authorized"])
    def test_accepts_negative_polarity_sample(self):
        r=PhysicalMeasurementAdapter.validate(self.sample(voltage_v=-19.0,polarity="CENTER_NEGATIVE",current_a=-0.25))
        self.assertEqual(r["polarity"],"CENTER_NEGATIVE")
    def test_rejects_simulation(self):
        with self.assertRaises(ValueError): PhysicalMeasurementAdapter.validate(self.sample(data_origin="SYNTHETIC_SIMULATION"))
    def test_requires_calibration_identifier(self):
        with self.assertRaises(ValueError): PhysicalMeasurementAdapter.validate(self.sample(calibration_id=""))
    def test_rejects_stale_sample(self):
        with self.assertRaises(ValueError): PhysicalMeasurementAdapter.validate(self.sample(timestamp_unix=time.time()-30))
    def test_rejects_bad_polarity_enum(self):
        with self.assertRaises(ValueError): PhysicalMeasurementAdapter.validate(self.sample(polarity="UNKNOWN_CENTER"))
    def test_rejects_polarity_sign_mismatch(self):
        with self.assertRaises(ValueError): PhysicalMeasurementAdapter.validate(self.sample(voltage_v=-19.0,polarity="CENTER_POSITIVE"))
    def test_rejects_boolean_as_numeric_voltage(self):
        with self.assertRaises(ValueError): PhysicalMeasurementAdapter.validate(self.sample(voltage_v=True))
    def test_rejects_out_of_range_values(self):
        with self.assertRaises(ValueError): PhysicalMeasurementAdapter.validate(self.sample(voltage_v=41.0))
        with self.assertRaises(ValueError): PhysicalMeasurementAdapter.validate(self.sample(current_a=10.1))
    def test_no_instrument_returns_no_data(self):
        r=PhysicalMeasurementAdapter(port="").poll()
        self.assertEqual(r["status"],"NO_VALID_MEASUREMENT"); self.assertIsNone(r["dc_jack_voltage_v"])
        self.assertFalse(r["charging_authorized"])
if __name__=="__main__": unittest.main()
