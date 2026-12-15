@echo off
rem Generate third_party/MANIFEST.sha256 for the boundary checker.
powershell -NoProfile -ExecutionPolicy Bypass -File "%~dp0make_third_party_manifest.ps1" %*
exit /b %ERRORLEVEL%
