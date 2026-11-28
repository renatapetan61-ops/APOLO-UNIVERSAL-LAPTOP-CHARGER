@echo off
setlocal
cd /d "%~dp0"
where py >nul 2>nul
if errorlevel 1 (
  echo Python 3 was not found. Install Python 3.11+ from python.org and enable Add to PATH.
  pause
  exit /b 1
)
py -3 -m py_compile apolo_host_agent.py apolo_diagnostics.py apolo_virtual_ics.py
if errorlevel 1 (
  echo Host Agent validation failed.
  pause
  exit /b 1
)
echo Starting APOLO Host Agent on 127.0.0.1:8765
echo This agent is read-only except for explicitly confirmed Windows system-file repair.
echo To connect Android, install Android Platform Tools, enable USB debugging and authorize this PC.
echo The agent will attempt adb reverse automatically.
py -3 apolo_host_agent.py
pause
