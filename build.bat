@echo off
echo Compiling Time Bank System...
g++ -std=c++14 main.cpp -o TimeBank.exe
if %ERRORLEVEL% GEQ 1 (
    echo Compilation failed!
) else (
    echo Compilation successful! Run TimeBank.exe to start.
)
