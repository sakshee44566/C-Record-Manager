@echo off
echo Building Record Manager...
gcc -Wall -Wextra -std=c11 -g -o record_manager.exe main.c record_manager.c
if %errorlevel% == 0 (
    echo Build successful! Run record_manager.exe to start the program.
) else (
    echo Build failed!
)
pause

