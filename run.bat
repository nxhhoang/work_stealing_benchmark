@echo off
setlocal EnableDelayedExpansion

@REM set BUILD_CMD=g++ -std=c++17 -Wall -Wextra -O2 -Iinclude -I. -g -o main.exe main.cpp src/AtomicStampReference.cpp src/AtomicStampReferencePointer.cpp src/BoundedDeque.cpp src/Tasks.cpp src/UnBoundedDeque.cpp -latomic -pthread

set BUILD_CMD=g++ -std=c++17 -O2 -pthread main.cpp src/*.cpp -Iinclude -I. -o benchmark.exe -latomic

echo Building project stealOne with command:
echo !BUILD_CMD!
echo ----------------------------------------

call !BUILD_CMD!
if !errorlevel! equ 0 (
    echo Build Successful!
) else (
    echo Build Failed
    exit /b 1 
)
pause