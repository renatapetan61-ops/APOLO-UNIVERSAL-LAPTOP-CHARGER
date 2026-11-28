import time,unittest
from apolo_physical_measurement import PhysicalMeasurementAdapter
class T(unittest.TestCase):
 def sample(self,**kw):
  d={"protocol":"apolo-electrical-meter/1","data_origin":"PHYSICAL_INSTRUMENT","instrument_id":"meter-01","calibration_id":"cal-01","sequence":1,"timestamp_unix":time.time(),"voltage_v":19.0,"current_a":0.0,"polarity":"CENTER_POSITIVE","connector_fit":"NOT_ASSESSED","self_test":True,"overrange":False};d.update(kw);return d
 def test_valid_real_sample(self): self.assertEqual(PhysicalMeasurementAdapter.validate(self.sample())["measurement_status"],"REAL_INSTRUMENT_SAMPLE")
 def test_reject_simulation(self):
  with self.assertRaises(ValueError):PhysicalMeasurementAdapter.validate(self.sample(data_origin="SYNTHETIC_SIMULATION"))
 def test_require_calibration(self):
  with self.assertRaises(ValueError):PhysicalMeasurementAdapter.validate(self.sample(calibration_id=""))
 def test_reject_stale(self):
  with self.assertRaises(ValueError):PhysicalMeasurementAdapter.validate(self.sample(timestamp_unix=time.time()-30))
 def test_reject_bad_polarity(self):
  with self.assertRaises(ValueError):PhysicalMeasurementAdapter.validate(self.sample(polarity="UNKNOWN_CENTER"))
 def test_no_instrument_no_data(self):
  a=PhysicalMeasurementAdapter(port="");r=a.poll();self.assertEqual(r["status"],"NO_VALID_MEASUREMENT");self.assertIsNone(r["dc_jack_voltage_v"])
