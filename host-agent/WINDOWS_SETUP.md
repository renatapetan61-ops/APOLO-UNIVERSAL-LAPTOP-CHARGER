# APOLO Windows Host Agent

## Requirements
- Windows 10/11 x64 or ARM64 with Python 3.11+.
- Android Platform Tools (ADB) only for the optional USB debugging reverse bridge.
- The agent binds to 127.0.0.1:8765 and does not expose a LAN listener.

## Start
Run `start_apolo_agent_windows.bat` from this folder. It compiles the Python modules, starts the read-only inventory service and attempts `adb reverse tcp:8765 tcp:8765`.

On the Android phone:
1. Enable Developer options and USB debugging.
2. Connect a known-good data cable.
3. Unlock the phone and approve the computer's RSA debugging prompt.
4. Keep the agent running. The app can then call `http://127.0.0.1:8765` through the ADB reverse tunnel.

ADB reverse is a real USB data path after authorization. A successful HTTP health response proves the app reached the agent through that bridge; it does not prove electrical charging, DC jack voltage or polarity.

## Endpoints
- `GET /v1/health`
- `GET /v1/inventory`
- `POST /v1/diagnostics/run`
- `GET /v1/virtual-hardware/snapshot`
- `GET /v1/laptop/positivo-s2065/compatibility`

## Power safety
All BMS, safety-controller, power-stage and USB-PD outputs in `hardware-virtual/` are emulated. The virtual power stage never switches and never energizes an output. OS battery and adapter telemetry are not DC jack measurements.

The S2065 reference profile uses 19 V × 3.42 A = 64.98 W based on the user's reported PA-1650-65 label. Compatible replacement-adapter listings report a 5.5 × 2.5 mm barrel plug; this is a reference, not a measurement of the actual notebook jack. Polarity remains unmeasured. Do not connect any experimental output.

## Tests
From repository root:
```powershell
py -3 -m unittest discover -s hardware-virtual -v
py -3 -m unittest discover -s host-agent -p "test_*.py" -v
```
