import unittest
from apolo_virtual_power_module import ApoloVirtualPowerModule

class VirtualPowerModuleTests(unittest.TestCase):
    def test_nominal_19v_65w_profile_is_only_simulated(self):
        module = ApoloVirtualPowerModule()
        report = module.run_cycle(input_voltage_v=24, target_voltage_v=19,
                                  requested_current_a=3.42, bms_state="READY")
        self.assertEqual(report["state"], "SIMULATED_REGULATION")
        self.assertEqual(report["virtual_output_voltage_v"], 19)
        self.assertEqual(report["virtual_output_power_w"], 64.98)
        self.assertFalse(report["physical_switching"])
        self.assertFalse(report["physical_output_enable"])

    def test_overcurrent_latches_and_blocks_virtual_rail(self):
        module = ApoloVirtualPowerModule()
        report = module.run_cycle(input_voltage_v=24, target_voltage_v=19,
                                  requested_current_a=4.2)
        self.assertEqual(report["state"], "PROTECTION_LATCHED")
        self.assertIn("OUTPUT_OVERCURRENT", report["latched_faults"])
        self.assertEqual(report["virtual_output_voltage_v"], 0)
        self.assertFalse(report["physical_output_enable"])

    def test_bms_interlock_and_latched_fault(self):
        module = ApoloVirtualPowerModule()
        report = module.run_cycle(input_voltage_v=24, target_voltage_v=19,
                                  requested_current_a=1, bms_state="FAULT_LATCHED")
        self.assertIn("BMS_NOT_READY", report["latched_faults"])
        self.assertFalse(report["power_good_simulated"])
        module.reset_faults()
        self.assertEqual(module.fault_latch, set())

    def test_thermal_and_input_protection(self):
        module = ApoloVirtualPowerModule()
        report = module.run_cycle(input_voltage_v=8, target_voltage_v=19,
                                  requested_current_a=1, board_temperature_c=90)
        self.assertIn("INPUT_UNDERVOLTAGE_LOCKOUT", report["latched_faults"])
        self.assertIn("THERMAL_SHUTDOWN", report["latched_faults"])

if __name__ == "__main__":
    unittest.main()
