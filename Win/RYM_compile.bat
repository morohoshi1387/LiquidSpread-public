@echo off
setlocal
chcp 65001 > nul

set "AE_PLUGIN_BUILD_DIR=C:\Program Files\Adobe\Adobe After Effects 2025\Support Files\Plug-ins\MyDev"

set "VSWHERE_PATH=%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe"
for /f "usebackq tokens=*" %%i in (`"%VSWHERE_PATH%" -latest -products * -requires Microsoft.Component.MSBuild -property installationPath`) do (
    set "VS_INSTALL_DIR=%%i"
)

set "DEV_CMD=%VS_INSTALL_DIR%\Common7\Tools\VsDevCmd.bat"
call "%DEV_CMD%" -arch=x64 > nul

if not exist "%AE_PLUGIN_BUILD_DIR%" (
    mkdir "%AE_PLUGIN_BUILD_DIR%"
)

msbuild LiquidSpread.sln /p:Configuration=Release /p:Platform=x64
