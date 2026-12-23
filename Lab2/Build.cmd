@echo off
setlocal
cd /d "%~dp0"
set "BDS=C:\Program Files (x86)\Embarcadero\Studio\23.0"
set "GLROOT=D:\GLXEngine"
set "PATH=%BDS%\bin;%PATH%"
if not exist Win32\Debug mkdir Win32\Debug
"%BDS%\bin\bcc32c.exe" -c -DUNICODE -D_UNICODE -tV -tW -D_USE_MATH_DEFINES -I"%GLROOT%\include\Win32" -I"%BDS%\include" -I"%BDS%\include\windows\crtl" -I"%BDS%\include\windows\sdk" -I"%BDS%\include\windows\rtl" -I"%BDS%\include\windows\vcl" -I"%BDS%\include\dinkumware64" HygViewer.cpp || goto fail
"%BDS%\bin\bcc32c.exe" -c -DUNICODE -D_UNICODE -tV -tW -D_USE_MATH_DEFINES -I"%GLROOT%\include\Win32" -I"%BDS%\include" -I"%BDS%\include\windows\crtl" -I"%BDS%\include\windows\sdk" -I"%BDS%\include\windows\rtl" -I"%BDS%\include\windows\vcl" -I"%BDS%\include\dinkumware64" src\fcHygViewer.cpp || goto fail
"%BDS%\bin\bcc32c.exe" -c -DUNICODE -D_UNICODE -tV -tW -D_USE_MATH_DEFINES -I"%GLROOT%\include\Win32" -I"%BDS%\include" -I"%BDS%\include\windows\crtl" -I"%BDS%\include\windows\sdk" -I"%BDS%\include\windows\rtl" -I"%BDS%\include\windows\vcl" -I"%BDS%\include\dinkumware64" src\fcTableGrid.cpp || goto fail
>link.rsp echo -Tpe -aa -Gn -L"%BDS%\lib\win32c\release;%BDS%\lib\win32\release;%BDS%\lib\win32\release\psdk;%GLROOT%\lib\Win32;src" c0w32w.obj HygViewer.obj fcHygViewer.obj fcTableGrid.obj,Win32\Debug\HygViewer.exe,,rtl.bpi vcl.bpi GLScene_RT.bpi xmlrtl.bpi vclimg.bpi VclSmp.bpi vclx.bpi import32.lib cw32mti.lib
"%BDS%\bin\ilink32.exe" @link.rsp || goto fail
echo Build OK: Win32\Debug\HygViewer.exe
exit /b 0
:fail
echo Build failed
exit /b 1
