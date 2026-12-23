@echo off
setlocal
cd /d "%~dp0"
set "PATH=%PUBLIC%\Documents\Embarcadero\Studio\23.0\Bpl;C:\Program Files (x86)\Embarcadero\Studio\23.0\bin;%PATH%"
if not exist Win32\Debug\RandomStars.exe (
    call Build.cmd
    if errorlevel 1 (
        pause
        exit /b 1
    )
)
start "" "%~dp0Win32\Debug\RandomStars.exe"
