"""APOLO Power Module: functional control-loop emulation, output hard-disabled.

This models power conversion behavior and protection decisions in software. It
never toggles a physical GPIO, PWM, MOSFET, relay, USB-C CC pin or power output.
"""
from __future__ import annotations

from dataclasses import dataclass

@dataclass(frozen=True)
class PowerModuleLimits:
    input_uvlo_v: float = 10.0
    input_ovlo_v: float = 60.0
    output_ovp_v: float = 20.5
    output_ocp_a: float = 4.0
    output_otp_c: float = 85.0
    max_power_w: float = 240.0
    soft_start_steps: int = 20

class ApoloVirtualPowerModule:
    """Stateful virtual DC/DC module with buck/boost, soft-start and protections."""
    PROTOCOL = "apolo-virtual-power-module/1"

    def __init__(self, limits: PowerModuleLimits | None = None):
        self.limits = limits or PowerModuleLimits()
        self.last_report: dict = {}
        self.fault_latch: set[str] = set()

    def reset_faults(self) -> dict:
        self.fault_latch.clear()
        return {"faults": [], "reset": True, "physical_output_enable": False}

    def run_cycle(self, *, input_voltage_v: float, target_voltage_v: float,
                  requested_current_a: float, board_temperature_c: float = 25.0,
                  bms_state: str = "READY", injected_faults: list[str] | None = None) -> dict:
        values = (input_voltage_v, target_voltage_v, requested_current_a, board_temperature_c)
        if any(v < 0 for v in values):
            raise ValueError("negative operating value")
        faults = set(injected_faults or [])
        if input_voltage_v < self.limits.input_uvlo_v: faults.add("INPUT_UNDERVOLTAGE_LOCKOUT")
        if input_voltage_v > self.limits.input_ovlo_v: faults.add("INPUT_OVERVOLTAGE_LOCKOUT")
        if target_voltage_v > self.limits.output_ovp_v: faults.add("OUTPUT_OVERVOLTAGE_REQUEST")
        if requested_current_a > self.limits.output_ocp_a: faults.add("OUTPUT_OVERCURRENT")
        if target_voltage_v * requested_current_a > self.limits.max_power_w: faults.add("POWER_LIMIT_EXCEEDED")
        if board_temperature_c >= self.limits.output_otp_c: faults.add("THERMAL_SHUTDOWN")
        if bms_state != "READY": faults.add("BMS_NOT_READY")
        self.fault_latch.update(faults)

        permitted = not self.fault_latch
        steps = self.limits.soft_start_steps if permitted else 0
        simulated_voltage = target_voltage_v if permitted else 0.0
        simulated_current = requested_current_a if permitted else 0.0
        self.last_report = {
            "protocol": self.PROTOCOL,
            "module": "APOLO-POWER-MODULE-VIRTUAL",
            "topology_model": "SYNCHRONOUS_BUCK_BOOST_CONTROL_LOOP",
            "state": "SIMULATED_REGULATION" if permitted else "PROTECTION_LATCHED",
            "input_voltage_v": input_voltage_v,
            "target_voltage_v": target_voltage_v,
            "virtual_output_voltage_v": simulated_voltage,
            "requested_current_a": requested_current_a,
            "virtual_output_current_a": simulated_current,
            "virtual_output_power_w": round(simulated_voltage * simulated_current, 3),
            "soft_start_steps_completed": steps,
            "soft_start_steps_total": self.limits.soft_start_steps,
            "power_good_simulated": permitted,
            "protections": {
                "uvlo": "TRIPPED" if "INPUT_UNDERVOLTAGE_LOCKOUT" in self.fault_latch else "CLEAR",
                "ovlo": "TRIPPED" if "INPUT_OVERVOLTAGE_LOCKOUT" in self.fault_latch else "CLEAR",
                "ovp": "TRIPPED" if "OUTPUT_OVERVOLTAGE_REQUEST" in self.fault_latch else "CLEAR",
                "ocp": "TRIPPED" if "OUTPUT_OVERCURRENT" in self.fault_latch else "CLEAR",
                "otp": "TRIPPED" if "THERMAL_SHUTDOWN" in self.fault_latch else "CLEAR",
                "power_limit": "TRIPPED" if "POWER_LIMIT_EXCEEDED" in self.fault_latch else "CLEAR",
                "bms_interlock": "TRIPPED" if "BMS_NOT_READY" in self.fault_latch else "CLEAR",
            },
            "latched_faults": sorted(self.fault_latch),
            "physical_switching": False,
            "physical_output_enable": False,
            "data_origin": "SOFTWARE_HARDWARE_EMULATION",
            "warning": "Virtual output values are calculations only; no electrical energy is produced.",
        }
        return self.last_report
