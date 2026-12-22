@echo off
rem Installs all four Falk Instruments plugins (VST3) into the standard Windows VST3 folder.
rem Needs administrator rights (the folder is under Program Files).
setlocal

net session >nul 2>&1
if %errorlevel% neq 0 (
    echo Asking for administrator rights ...
    powershell -NoProfile -Command "Start-Process -FilePath '%~f0' -Verb RunAs"
    exit /b
)

set "DIR=%CommonProgramFiles%\VST3"
set "FAILED="
if not exist "%DIR%" mkdir "%DIR%"

echo Falk Instruments - installing all four plugins
echo.
call :one AD-6
call :one SH-812
call :one mdl4
call :one LS-40
echo.
if defined FAILED (
    echo Something went wrong, see above. Close your DAW and try again.
) else (
    echo Done! The plugins are in %DIR%
    echo Restart your DAW. They are under Falk Instruments among the VST3 instruments.
)
echo.
pause
exit /b

:one
set "SRC=%~dp0Plugins\%~1.vst3"
if not exist "%SRC%" (
    echo   %~1: NOT FOUND. Unzip the whole archive first.
    set FAILED=1
    exit /b
)
if exist "%DIR%\%~1.vst3" rmdir /s /q "%DIR%\%~1.vst3"
xcopy "%SRC%" "%DIR%\%~1.vst3\" /e /i /q /y >nul
if errorlevel 1 (
    echo   %~1: FAILED
    set FAILED=1
) else (
    echo   %~1: installed
)
exit /b
