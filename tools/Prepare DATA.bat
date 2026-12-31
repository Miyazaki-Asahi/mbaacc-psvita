@echo off
setlocal DisableDelayedExpansion
set "check=import sys; sys.exit(sys.version_info < (3, 8))"
py -3 -c "%check%" >nul 2>&1
if errorlevel 1 goto python
py -3 -B -X utf8 "%~dp0windows_menu.py" "%~1"
goto done
:python
python -c "%check%" >nul 2>&1
if errorlevel 1 (
    echo Please install Python 3.8 or newer.
    pause
    exit /b 1
)
python -B -X utf8 "%~dp0windows_menu.py" "%~1"
:done
set "rc=%errorlevel%"
echo.
pause
exit /b %rc%
