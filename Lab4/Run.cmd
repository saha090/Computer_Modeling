@echo off
setlocal
cd /d "%~dp0"
set "PATH=%PUBLIC%\Documents\Embarcadero\Studio\23.0\Bpl;C:\Program Files (x86)\Embarcadero\Studio\23.0\bin;%PATH%"
for %%K in (O B A F G K M) do (
    for %%F in (%%K.bin %%K_DT.sqlite %%K_VD.sqlite) do if not exist data\%%F (
        call Compute.cmd || exit /b 1
    )
)
if not exist Win32\Debug\StarCube.exe (
    call Build.cmd
    if errorlevel 1 (
        pause
        exit /b 1
    )
)
start "" "%~dp0Win32\Debug\StarCube.exe"
