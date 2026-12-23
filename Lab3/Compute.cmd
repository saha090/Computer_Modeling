@echo off
setlocal
cd /d "%~dp0"
if not exist tetgen.exe (
    if not exist "%~1\tetgen.cpp" (
        echo Pass the extracted TetGen_BatForComputation\src folder as the first argument.
        exit /b 1
    )
    set "PATH=C:\msys64\ucrt64\bin;%PATH%"
    g++.exe -O2 -static "%~1\tetgen.cpp" "%~1\predicates.cpp" -o tetgen.exe || exit /b 1
)
python prepare.py || exit /b 1
python extract.py || exit /b 1
