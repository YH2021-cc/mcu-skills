@echo off
rem Run the host FSM test template; adjust the source list in run_host_tests.ps1 for the project.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0run_host_tests.ps1" %*
exit /b %ERRORLEVEL%
