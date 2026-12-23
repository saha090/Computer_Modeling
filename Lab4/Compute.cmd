@echo off
setlocal
cd /d "%~dp0"
if not exist tetgen.exe if not exist ..\Lab3\tetgen.exe (
    if not exist "%~1\tetgen.cpp" (
        echo Provide the TetGen source directory or place tetgen.exe here.
        exit /b 1
    )
    "C:\msys64\ucrt64\bin\g++.exe" -O2 -static "%~1\tetgen.cpp" "%~1\predicates.cpp" -o tetgen.exe || exit /b 1
)
python compute.py || exit /b 1
