@echo off
setlocal enabledelayedexpansion

set EXE=benchmark.exe
set MODE=scalability
set SCENARIO=Random
set RUNS=40
set DELAY=2

echo =====================================
echo Running %EXE% %MODE% %SCENARIO%
echo Total runs: %RUNS%
echo Delay between runs: %DELAY% seconds
echo =====================================

for /L %%i in (1,1,%RUNS%) do (
    echo.
    echo ---------- Run %%i / %RUNS% ----------
    %EXE% %MODE% %SCENARIO%
    timeout /t %DELAY% >nul
)

echo.
echo =====================================
echo ALL RUNS COMPLETED
echo =====================================
pause
