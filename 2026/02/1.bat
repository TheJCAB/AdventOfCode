@echo off
setlocal enabledelayedexpansion

if not exist "%~dp0input.txt" (
    echo input.txt not found.
    exit /b 1
)

echo. > "%~dp0input.asm"

rem Get the input as an ASM file
for /F %%i in (%~dp0input.txt) do (
    call :outputLine "%%i"
)

ml64 "/I%~dp0." /c "/Fo%~dp01.obj" "%~dp01.asm"
link /machine:x64 /subsystem:console /entry:start /nodefaultlib "/out:%~dp01.exe" "%~dp01.obj" kernel32.lib
"%~dp01.exe"

exit /b

:outputLine
set aoc_02_line=%~1

rem Split the input into MASM-friendly chunks of 200 characters each
:outputLineLoop
    if "%aoc_02_line%"=="" goto :eof
    echo             db "%aoc_02_line:~0,200%" >> "%~dp0input.asm"
    set aoc_02_line=%aoc_02_line:~200%
goto :outputLineLoop
