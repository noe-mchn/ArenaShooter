@echo off
setlocal EnableDelayedExpansion

REM Parse arguments
set "FIX_DEBUG=1"
set "FIX_RELEASE=1"

if /I "%1"=="debug" (
    set "FIX_RELEASE=0"
)
if /I "%1"=="release" (
    set "FIX_DEBUG=0"
)

echo ========================================
echo  DLL Fix - Debug + Release
echo ========================================
echo.

REM ========================================
REM              Fix Debug
REM ========================================
if "%FIX_DEBUG%"=="1" (
    echo [DEBUG] Fixing Debug DLLs...
    
    set "OGRE_DEBUG=external\ogre-next\build\bin\Debug"
    set "GAME_DEBUG=build\main\Debug"
    
    if not exist "!GAME_DEBUG!\MyGame.exe" (
        echo [SKIP] Debug build not found
    ) else if not exist "!OGRE_DEBUG!" (
        echo [ERROR] OgreNext Debug binaries not found: !OGRE_DEBUG!
        echo Build OgreNext in Debug first
    ) else (
        echo Copying Debug DLLs from: !OGRE_DEBUG!
        echo                     to: !GAME_DEBUG!
        xcopy /Y /I "!OGRE_DEBUG!\*.dll" "!GAME_DEBUG!\"
        
        if !ERRORLEVEL! EQU 0 (
            echo [OK] Debug DLLs copied
            echo.
            echo Debug DLLs:
            dir /B "!GAME_DEBUG!\*.dll" | findstr "_d.dll"
        ) else (
            echo [ERROR] Failed to copy Debug DLLs
        )
    )
    echo.
)

REM ========================================
REM             Fix Release
REM ========================================
if "%FIX_RELEASE%"=="1" (
    echo [RELEASE] Fixing Release DLLs...
    
    set "OGRE_RELEASE=external\ogre-next\build\bin\Release"
    set "GAME_RELEASE=build\main\Release"
    
    if not exist "!GAME_RELEASE!\MyGame.exe" (
        echo [SKIP] Release build not found
    ) else if not exist "!OGRE_RELEASE!" (
        echo [ERROR] OgreNext Release binaries not found: !OGRE_RELEASE!
        echo.
        echo Build OgreNext in Release:
        echo   cd external\ogre-next\build
        echo   cmake --build . --config Release
        echo.
    ) else (
        echo Removing any Debug DLLs from Release folder...
        del /Q "!GAME_RELEASE!\*_d.dll" 2>nul
        
        echo Copying Release DLLs from: !OGRE_RELEASE!
        echo                        to: !GAME_RELEASE!
        xcopy /Y /I "!OGRE_RELEASE!\*.dll" "!GAME_RELEASE!\"
        
        if !ERRORLEVEL! EQU 0 (
            echo [OK] Release DLLs copied
            echo.
            echo Release DLLs ^(should NOT have _d suffix^):
            dir /B "!GAME_RELEASE!\*.dll"
            echo.
            
            REM Verify no Debug DLLs in Release
            dir /B "!GAME_RELEASE!\*_d.dll" 2>nul | find "_d.dll" >nul
            if !ERRORLEVEL! EQU 0 (
                echo [WARNING] Still found Debug DLLs in Release folder!
                dir /B "!GAME_RELEASE!\*_d.dll"
            ) else (
                echo [OK] No Debug DLLs in Release folder
            )
        ) else (
            echo [ERROR] Failed to copy Release DLLs
        )
    )
    echo.
)

echo ========================================
echo  DLL Fix Complete
echo ========================================
echo.

pause