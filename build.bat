@echo off
REM Build script for Time Library (Windows)

echo ========================================
echo Building Time Library
echo ========================================
echo.

REM Create build directory
if not exist build mkdir build

REM Compile time library interface
echo Compiling time library interface...
gcc -c timeLib.c -o build/timeLib.o -I. -std=c99 -Wall
if errorlevel 1 goto error

REM Compile Windows implementation
echo Compiling Windows time implementation...
gcc -c implementations/timeLib_windows.c -o build/timeLib_windows.o -I. -std=c99 -Wall
if errorlevel 1 goto error

REM Compile RTC implementation
echo Compiling RTC implementation...
gcc -c implementations/timeLib_rtc.c -o build/timeLib_rtc.o -I. -std=c99 -Wall
if errorlevel 1 goto error

REM Compile HTTP implementation
echo Compiling HTTP implementation...
gcc -c implementations/timeLib_http.c -o build/timeLib_http.o -I. -std=c99 -Wall
if errorlevel 1 goto error

REM Compile time utilities
echo Compiling time utilities...
gcc -c timeLib_utils.c -o build/timeLib_utils.o -I. -std=c99 -Wall
if errorlevel 1 goto error

REM Compile example
echo Compiling example...
gcc -c examples/example_main.c -o build/example_main.o -I. -std=c99 -Wall
if errorlevel 1 goto error

REM Link example
echo Linking...
gcc build/timeLib.o build/timeLib_windows.o build/timeLib_rtc.o build/timeLib_http.o build/timeLib_utils.o build/example_main.o -o build/example.exe -std=c99 -lwinhttp -lws2_32
if errorlevel 1 goto error
if errorlevel 1 goto error

echo.
echo ========================================
echo Build successful!
echo ========================================
echo.
echo Run: build\example.exe
echo.
goto end

:error
echo.
echo ========================================
echo Build failed!
echo ========================================
exit /b 1

:end
