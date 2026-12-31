@echo off
setlocal
for /f "tokens=2 delims=:" %%i in ('chcp') do set "OLD_CP=%%i"
chcp 65001 >nul
set "RESULT=1"

:: 出力先の指定がなければ、テンプレートと同じ MyDev に配置する。
if not defined AE_PLUGIN_BUILD_DIR set "AE_PLUGIN_BUILD_DIR=C:\Program Files\Adobe\Adobe After Effects 2025\Support Files\Plug-ins\MyDev"

echo ========================================
echo AE Plugin Build Script - LiquidSpread
echo ========================================
echo AE_PLUGIN_BUILD_DIR: "%AE_PLUGIN_BUILD_DIR%"
echo.

:: 開発者コマンドプロンプト以外では Visual Studio のインストール先を調べる。
set "BUILD_EXE=MSBuild.exe"
where MSBuild.exe >nul 2>&1
if errorlevel 1 (
    set "BUILD_EXE="
    for /f "usebackq delims=" %%i in (`"%ProgramFiles(x86)%\Microsoft Visual Studio\Installer\vswhere.exe" -latest -products * -requires Microsoft.Component.MSBuild -find MSBuild\**\Bin\MSBuild.exe`) do set "BUILD_EXE=%%i"
)
if not defined BUILD_EXE (
    echo [ERROR] MSBuild が見つかりません。Visual Studio の開発者コマンドプロンプトから実行してください。
    goto finish
)

:: Visual Studio 2019 では、このビルドに限り v142 を使う。
set "TOOLSET_ARG="
"%BUILD_EXE%" -nologo -version | findstr /B /L "16." >nul
if not errorlevel 1 (
    echo Visual Studio 2019 を検出したため v142 を使用します。
    set "TOOLSET_ARG=/p:PlatformToolset=v142"
)

if not exist "%AE_PLUGIN_BUILD_DIR%\" (
    mkdir "%AE_PLUGIN_BUILD_DIR%"
    if errorlevel 1 (
        echo [ERROR] 出力フォルダを作成できません。書き込み権限を確認してください。
        goto finish
    )
)

pushd "%~dp0Win" || goto finish
"%BUILD_EXE%" LiquidSpread.sln /p:Configuration=Release /p:Platform=x64 %TOOLSET_ARG% %*
set "RESULT=%ERRORLEVEL%"
popd

if "%RESULT%"=="0" (
    echo ビルド成功！
    echo 出力先: "%AE_PLUGIN_BUILD_DIR%\RYM_LiquidSpread.aex"
) else (
    echo [ERROR] ビルドに失敗しました。エラーコード: %RESULT%
)

:finish
pause
if defined OLD_CP chcp %OLD_CP% >nul
exit /b %RESULT%
