"""Virtual compatibility model for the Positivo Unique TV S2065.

All values are a software reference profile, never electrical measurements.
"""
from dataclasses import asdict, dataclass

@dataclass(frozen=True)
class LaptopPowerProfile:
    model: str = "Positivo Unique TV S2065"
    dc_voltage_v: float = 19.0
    rated_current_a: float = 3.42
    rated_power_w: float = 64.98
    connector_outer_diameter_mm: float = 5.5
    connector_inner_diameter_mm: float = 2.5
    connector_type: str = "DC barrel 5.5 x 2.5 mm (reported by compatible replacement-adapter listings)"
    polarity: str = "UNVERIFIED — center-positive must not be assumed"
    source_label: str = "User-reported adapter PA-1650-65 label"
    evidence_origin: str = "REFERENCE_PROFILE_NOT_MEASURED"

class PositivoS2065Compatibility:
    PROFILE = LaptopPowerProfile()

    @classmethod
    def report(cls):
        p = cls.PROFILE
        return {
            "protocol": "apolo-laptop-compatibility/1",
            "target": asdict(p),
            "power_calculation": {
                "voltage_v": p.dc_voltage_v,
                "current_a": p.rated_current_a,
                "power_w": round(p.dc_voltage_v * p.rated_current_a, 2),
                "matches_65w_class": True,
            },
            "connector_assessment": {
                "reported_size_mm": "5.5 x 2.5",
                "fit_status": "REFERENCE_ONLY — verify against the notebook jack and original plug",
                "polarity_status": "NOT_MEASURED",
            },
            "electrical_validation": {
                "jack_voltage_v": None,
                "polarity": "UNMEASURED",
                "controlled_load_test": "NOT_PERFORMED",
                "physical_measurement_source": None,
                "charging_authorized": False,
            },
            "virtual_power_module": {
                "mode": "HARDWARE_EMULATION",
                "requested_output_voltage_v": p.dc_voltage_v,
                "requested_load_current_a": p.rated_current_a,
                "calculated_power_w": round(p.dc_voltage_v * p.rated_current_a, 2),
                "switching": False,
                "output_enable": False,
            },
            "decision": "REFERENCE_PROFILE_MATCH_ONLY_NOT_SAFE_TO_CONNECT",
            "warnings": [
                "Connector dimensions are sourced from compatible replacement-adapter listings, not a physical measurement of this unit.",
                "Do not assume center-positive polarity without measuring the original adapter output and confirming the notebook input marking.",
                "A software model cannot test a physical load or verify the notebook jack.",
                "Never connect an experimental output to the notebook."
            ],
        }
