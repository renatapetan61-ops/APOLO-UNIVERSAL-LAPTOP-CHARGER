import unittest
from apolo_laptop_compatibility import PositivoS2065Compatibility

class PositivoCompatibilityTests(unittest.TestCase):
    def test_reference_power(self):
        report = PositivoS2065Compatibility.report()
        self.assertEqual(report["power_calculation"]["power_w"], 64.98)
        self.assertEqual(report["target"]["dc_voltage_v"], 19.0)
        self.assertEqual(report["target"]["rated_current_a"], 3.42)

    def test_connector_is_reference_only(self):
        report = PositivoS2065Compatibility.report()
        self.assertIn("5.5 x 2.5", report["connector_assessment"]["reported_size_mm"])
        self.assertEqual(report["connector_assessment"]["polarity_status"], "NOT_MEASURED")

    def test_never_authorizes_power(self):
        report = PositivoS2065Compatibility.report()
        self.assertFalse(report["electrical_validation"]["charging_authorized"])
        self.assertFalse(report["virtual_power_module"]["output_enable"])
        self.assertFalse(report["virtual_power_module"]["switching"])
        self.assertIsNone(report["electrical_validation"]["jack_voltage_v"])

if __name__ == "__main__":
    unittest.main()
