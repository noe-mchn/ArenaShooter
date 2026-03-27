@echo off
setlocal EnableDelayedExpansion

REM Parse arguments
set "BUILD_DEBUG=1"
set "BUILD_RELEASE=0"

if /I "%1"=="release" (
    set "BUILD_DEBUG=0"
    set "BUILD_RELEASE=1"
)
if /I "%1"=="both" (
    set "BUILD_DEBUG=1"
    set "BUILD_RELEASE=1"
)
if /I "%1"=="all" (
    set "BUILD_DEBUG=1"
    set "BUILD_RELEASE=1"
)

echo ========================================
echo  Quick Rebuild - Your Project Only
echo ========================================
echo.

if not exist "build" (
    echo [ERROR] Build directory does not exist
    echo Run build.bat first to create it
    pause
    exit /b 1
)

cd build

echo [1/3] Reconfiguring CMake to detect new files...
cmake ..
if %ERRORLEVEL% NEQ 0 (
    echo.
    echo [ERROR] CMake reconfiguration failed
    cd ..
    pause
    exit /b 1
)

echo.

REM Build Debug
if "%BUILD_DEBUG%"=="1" (
    echo [2/3] Rebuilding Debug...
    cmake --build . --config Debug --parallel 4

    if %ERRORLEVEL% NEQ 0 (
        echo.
        echo [ERROR] Debug build failed
        cd ..
        pause
        exit /b 1
    )

    echo [OK] Debug build successful
    echo.
)

REM Build Release
if "%BUILD_RELEASE%"=="1" (
    echo [3/3] Rebuilding Release...
    cmake --build . --config Release --parallel 4
    
    if %ERRORLEVEL% EQU 0 (
        echo [OK] Release build successful
    ) else (
        echo [WARNING] Release build failed
    )
    echo.
)

cd ..

echo.
echo ========================================
echo  Rebuild Complete!
echo ========================================
echo.

if "%BUILD_DEBUG%"=="1" (
    echo Debug:   build\main\Debug\MyGame.exe
)
if "%BUILD_RELEASE%"=="1" (
    echo Release: build\main\Release\MyGame.exe
)
echo.
pause