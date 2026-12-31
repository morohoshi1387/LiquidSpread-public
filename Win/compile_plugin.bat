@echo off
setlocal
chcp 65001 > nul

:: AE_PLUGIN_BUILD_DIRをAfter Effectsのプラグインフォルダ内のMyDevに設定します
set "AE_PLUGIN_BUILD_DIR=C:\Program Files\Adobe\Adobe After Effects 2025\Support Files\Plug-ins\MyDev"

echo.
echo ========================================
echo After Effects Plugin Build Script
echo ========================================

:: Find vswhere.exe
set "VSWHERE_PATH="
if exist "%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" (
    set "VSWHERE_PATH=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
) else if exist "%ProgramFiles%\Microsoft Visual Studio\Installer\vswhere.exe" (
    set "VSWHERE_PATH=%ProgramFiles%\Microsoft Visual Studio\Installer\vswhere.exe"
)

if "%VSWHERE_PATH%"=="" (
    echo [ERROR] vswhere.exe not found.
    pause
    exit /b 1
)

:: Get VS Installation Path
for /f "usebackq tokens=*" %%i in (`"%VSWHERE_PATH%" -latest -products * -requires Microsoft.Component.MSBuild -property installationPath`) do (
    set "VS_INSTALL_DIR=%%i"
)

if "%VS_INSTALL_DIR%"=="" (
    echo [ERROR] Visual Studio installation directory not found.
    pause
    exit /b 1
)

:: Setup Dev Env (VsDevCmd.bat)
set "DEV_CMD=%VS_INSTALL_DIR%\Common7\Tools\VsDevCmd.bat"
if not exist "%DEV_CMD%" (
    echo [ERROR] VsDevCmd.bat not found: "%DEV_CMD%"
    pause
    exit /b 1
)

echo Setting up Visual Studio environment...
call "%DEV_CMD%" -arch=x64 > nul

:: Ensure output directory exists
if not exist "%AE_PLUGIN_BUILD_DIR%" (
    echo Creating output directory: "%AE_PLUGIN_BUILD_DIR%"
    mkdir "%AE_PLUGIN_BUILD_DIR%"
    if %errorlevel% neq 0 (
        echo [ERROR] Failed to create directory. Try running as Administrator.
        pause
        exit /b %errorlevel%
    )
)

echo AE_PLUGIN_BUILD_DIR: %AE_PLUGIN_BUILD_DIR%
echo.

:: Run MSBuild
echo Running MSBuild...
msbuild LiquidSpread.sln /p:Configuration=Release /p:Platform=x64
if %errorlevel% neq 0 (
    echo.
    echo [ERROR] Build failed with error code %errorlevel%.
    pause
    exit /b %errorlevel%
)

echo.
echo ========================================
echo Build successful!
echo Output: %AE_PLUGIN_BUILD_DIR%
echo ========================================
pause
