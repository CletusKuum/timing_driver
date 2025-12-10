@echo off
REM Build script for Time Library Unit Tests (Windows)

echo ========================================
echo Building Time Library Unit Tests
echo ========================================
echo.

REM Create build directory
if not exist build mkdir build
if not exist build\tests mkdir build\tests

REM Compile time library interface
echo Compiling time library interface...
gcc -c ..\timeLib.c -o build\timeLib.o -I.. -std=c99 -Wall
if errorlevel 1 goto error

REM Compile time utilities
echo Compiling time utilities...
gcc -c ..\timeLib_utils.c -o build\timeLib_utils.o -I.. -std=c99 -Wall
if errorlevel 1 goto error

REM Compile test file
echo Compiling unit tests...
gcc -c test_timeLib.c -o build\tests\test_timeLib.o -I.. -I. -std=c99 -Wall
if errorlevel 1 goto error

REM Link test executable
echo Linking tests...
gcc build\timeLib.o build\timeLib_utils.o build\tests\test_timeLib.o -o build\tests\test_timeLib.exe -std=c99
if errorlevel 1 goto error

echo.
echo ========================================
echo Build successful!
echo ========================================
echo.
echo Run: build\tests\test_timeLib.exe
echo.
goto end

:error
echo.
echo ========================================
echo Build failed!
echo ========================================
exit /b 1

:end

