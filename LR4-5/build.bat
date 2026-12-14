@echo off
cd /d "%~dp0"
nasm -f win64 part1\task1.asm -o part1\task1.obj || goto fail
gcc -g part1\task1.obj -o part1\task1.exe || goto fail
nasm -f win64 part2\replace.asm -o part2\replace.obj || goto fail
gcc -g -Wall -Wextra part2\main.c part2\replace.obj -o part2\lab2.exe || goto fail
echo Build OK
goto end
:fail
echo Build FAILED
:end
pause
