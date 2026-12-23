@echo off
setlocal
rem Remove only known build outputs in direct Lab* projects.
pushd "%~dp0" || exit /b 1
set "failed=0"
for /d %%D in (Lab*) do (
    if exist "%%D\*.cbproj" (
        for %%F in ("%%D\*.obj" "%%D\*.obj-*" "%%D\link.rsp" "%%D\ui.rsp" "%%D\check_cloud.exe") do (
            if exist "%%~fF" del /q "%%~fF" || set "failed=1"
        )
        for %%P in (Win32 Win64 Win64x) do for %%C in (Debug Release) do (
            if exist "%%D\%%P\%%C\" (
                for %%E in (exe obj pch map tds ilc ild ilf ils pdi rsp dcu log #00) do (
                    if exist "%%D\%%P\%%C\*.%%E" del /q "%%D\%%P\%%C\*.%%E" || set "failed=1"
                )
            )
        )
    )
)
popd
exit /b %failed%
