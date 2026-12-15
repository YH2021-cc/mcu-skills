@echo off
rem Run the layer-boundary checker without requiring a machine-wide execution policy change.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0check_layers.ps1" %*
exit /b %ERRORLEVEL%
