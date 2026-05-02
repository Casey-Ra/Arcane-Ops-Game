@echo off
setlocal EnableExtensions
cd /d "%~dp0"
set "PROJECT=%cd%\ArcaneOps.uproject"

if defined UE_ENGINE_ROOT (
  set "BUILD_BAT=%UE_ENGINE_ROOT%\Engine\Build\BatchFiles\Build.bat"
) else (
  set "BUILD_BAT=%ProgramFiles%\Epic Games\UE_5.6\Engine\Build\BatchFiles\Build.bat"
)

if not exist "%BUILD_BAT%" (
  echo ERROR: Build.bat not found:
  echo   %BUILD_BAT%
  echo Install UE 5.6 from the Epic Launcher, or set UE_ENGINE_ROOT to your engine root
  echo ^(the folder that contains the Engine directory, e.g. D:\UE_5.6^).
  exit /b 1
)

echo.
echo ArcaneOpsEditor Win64 Development
echo Project: %PROJECT%
echo If the build says Live Coding is active, close Unreal Editor and run this again.
echo.

"%BUILD_BAT%" ArcaneOpsEditor Win64 Development -Project="%PROJECT%" -WaitMutex
exit /b %ERRORLEVEL%
