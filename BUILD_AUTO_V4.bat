@echo off
setlocal
cd /d "%~dp0" || exit /b 1
set "STAGE=preflight"
if not exist "CMakeLists.txt" goto failed
if not exist "launcher\ui\McbgHome.inc" goto failed

set "VCPKG_COMMIT=ed403b337098c6dab8fbdf4dfdba9ec89612eb27"

if not defined MCBG_QT_ROOT set "MCBG_QT_ROOT=%LOCALAPPDATA%\Qt\6.8.3\msvc2022_64"
if not defined CMAKE_PREFIX_PATH set "CMAKE_PREFIX_PATH=%MCBG_QT_ROOT%"
set "QT_DEPLOY=%MCBG_QT_ROOT%\bin\windeployqt.exe"
if not exist "%QT_DEPLOY%" goto failed

rem JDK 17 (or 8) is required for the legacy Java 7 source target.
if not defined MCBG_JDK_HOME (
    for /d %%J in ("%ProgramFiles%\Eclipse Adoptium\jdk-17*") do if exist "%%~fJ\bin\javac.exe" set "MCBG_JDK_HOME=%%~fJ"
)
if not defined MCBG_JDK_HOME (
    for /d %%J in ("%ProgramFiles%\Eclipse Adoptium\jdk-8*") do if exist "%%~fJ\bin\javac.exe" set "MCBG_JDK_HOME=%%~fJ"
)
if not defined MCBG_JDK_HOME goto failed
for %%F in (java.exe javac.exe jar.exe) do if not exist "%MCBG_JDK_HOME%\bin\%%F" goto failed
set "JAVA_HOME=%MCBG_JDK_HOME%"
set "PATH=%MCBG_JDK_HOME%\bin;%MCBG_QT_ROOT%\bin;%PATH%"
echo JDK: "%MCBG_JDK_HOME%"
javac -version || goto failed


where cmake >nul 2>nul || goto failed
where git >nul 2>nul || goto failed

set "STAGE=vcpkg"
if exist "vcpkg\.git" goto check_vcpkg

git init vcpkg || goto failed
git -C vcpkg remote add origin https://github.com/microsoft/vcpkg.git || goto failed
git -C vcpkg fetch --depth=1 origin %VCPKG_COMMIT% || goto failed
git -C vcpkg checkout --detach FETCH_HEAD || goto failed

:check_vcpkg

set "ACTUAL_COMMIT="
for /f %%i in ('git -C vcpkg rev-parse HEAD') do set "ACTUAL_COMMIT=%%i"

if /I not "%ACTUAL_COMMIT%"=="%VCPKG_COMMIT%" goto failed

call vcpkg\bootstrap-vcpkg.bat -disableMetrics
if errorlevel 1 goto failed

set "STAGE=prepare package"
set "STAMP="
for /f %%I in ('powershell -NoProfile -Command "Get-Date -Format yyyyMMdd_HHmmss_fff"') do set "STAMP=%%I"
if not defined STAMP goto failed
if not defined MCBG_RELEASE_ROOT set "MCBG_RELEASE_ROOT=%USERPROFILE%\Desktop\MCBG_RELEASES"
if not defined MCBG_RELEASE_ROOT goto failed
set "DIST=%MCBG_RELEASE_ROOT%\MCBG_DIST_%STAMP%"
set "ZIP=%DIST%.zip"
if exist "%DIST%" goto failed
if exist "%ZIP%" goto failed
mkdir "%DIST%" || goto failed

set "STAGE=configure"
cmake -S . -B build ^
 -G "Visual Studio 17 2022" -A x64 ^
 "-DCMAKE_PREFIX_PATH=%CMAKE_PREFIX_PATH%" ^
 "-DCMAKE_INSTALL_PREFIX:PATH=%DIST%" ^
 "-DCMAKE_TOOLCHAIN_FILE=%CD%\vcpkg\scripts\buildsystems\vcpkg.cmake" ^
 -DVCPKG_TARGET_TRIPLET=x64-windows ^
 "-DJava_JAVA_EXECUTABLE:FILEPATH=%MCBG_JDK_HOME%\bin\java.exe" ^
 "-DJava_JAVAC_EXECUTABLE:FILEPATH=%MCBG_JDK_HOME%\bin\javac.exe" ^
 "-DJava_JAR_EXECUTABLE:FILEPATH=%MCBG_JDK_HOME%\bin\jar.exe" ^
 -DLauncher_APP_BINARY_NAME=MCBG_CLIENT ^
 "-DLauncher_DISPLAY_NAME=MCBG CLIENT" ^
 -DLauncher_MSA_CLIENT_ID=d546879b-803f-4563-bce9-784c0f4e0e83 ^
 -DLauncher_CURSEFORGE_API_KEY:STRING= ^
 -DLauncher_IMGUR_CLIENT_ID:STRING=

if errorlevel 1 goto failed

set "STAGE=build"
rem Build the complete default target set, including Windows helper executables.
cmake --build build --config Release
if errorlevel 1 goto failed
if not exist "build\Release\MCBG_CLIENT.exe" goto failed
if not exist "build\Release\MCBG_CLIENT_filelink.exe" (
    echo MISSING: build\Release\MCBG_CLIENT_filelink.exe
    goto failed
)
for %%F in (NewLaunch.jar NewLaunchLegacy.jar JavaCheck.jar) do if not exist "build\jars\%%F" goto failed

set "STAGE=cmake install"
rem Keep configure-time and install-time prefixes identical.
cmake --install build --config Release --prefix "%DIST%"
if errorlevel 1 goto failed
copy /Y "build\Release\MCBG_CLIENT.exe" "%DIST%\" >nul || goto failed

rem Copy build-time app-local DLLs if present. Never copy old launcher user data.
set "STAGE=app-local DLLs"
if exist "build\Release\*.dll" (
    copy /Y "build\Release\*.dll" "%DIST%\" >nul || goto failed
)

set "STAGE=Qt deployment"
"%QT_DEPLOY%" --release "%DIST%\MCBG_CLIENT.exe"
if errorlevel 1 goto failed

set "STAGE=required file verification"
for %%F in (MCBG_CLIENT.exe MCBG_CLIENT_filelink.exe Qt6Core.dll Qt6Gui.dll Qt6Widgets.dll Qt6Network.dll Qt6NetworkAuth.dll Qt6OpenGL.dll Qt6Xml.dll platforms\qwindows.dll jars\NewLaunch.jar jars\NewLaunchLegacy.jar jars\JavaCheck.jar) do (
    if not exist "%DIST%\%%F" (
        echo MISSING: %%F
        goto failed
    )
    for %%A in ("%DIST%\%%F") do if %%~zA EQU 0 goto failed
)

rem Preserve root license/notice files from the source, if present.
set "STAGE=license notices"
for %%F in (COPYING* LICENSE* NOTICE* AUTHORS*) do if exist "%%F" if not exist "%%F\" (
    copy /Y "%%F" "%DIST%\" >nul || goto failed
)

rem Package only the reviewed MCBG assets; do not copy existing mods or user data.
set "STAGE=MCBG assets and official AutoModpack"
set "AM_NAME=automodpack-mc1.20.1-forge-4.0.7.jar"
set "AM_SHA256=bfdabd369db011d028308cb380d184f602b89c643184e4b677f3864fdc641b2d"
set "AM_URL=https://github.com/Skidamek/AutoModpack/releases/download/v4.0.7/%AM_NAME%"
if not exist "%DIST%\mcbg_assets\automodpack\" (
    mkdir "%DIST%\mcbg_assets\automodpack" || goto failed
)
for %%F in (mcbg_config.json default_options.txt) do (
    if not exist "mcbg_assets\%%F" goto failed
    copy /Y "mcbg_assets\%%F" "%DIST%\mcbg_assets\" >nul || goto failed
)
set "AM_DIR=%DIST%\mcbg_assets\automodpack"
set "AM_FILE=%AM_DIR%\%AM_NAME%"
powershell -NoProfile -Command "$ErrorActionPreference='Stop'; [Net.ServicePointManager]::SecurityProtocol=[Net.SecurityProtocolType]::Tls12; $tmp=$env:AM_FILE+'.download'; Invoke-WebRequest -UseBasicParsing -Uri $env:AM_URL -OutFile $tmp; if ((Get-FileHash -Algorithm SHA256 -LiteralPath $tmp).Hash -ne $env:AM_SHA256) { throw 'AutoModpack SHA256 mismatch' }; $other=@(Get-ChildItem -LiteralPath $env:AM_DIR -File -Filter '*.jar' | Where-Object {$_.Name -ne $env:AM_NAME}); if ($other.Count -ne 0) {throw 'Unexpected extra JAR in package'}; Move-Item -LiteralPath $tmp -Destination $env:AM_FILE -Force; Write-Host 'OFFICIAL AUTOMODPACK SHA256 OK'"
if errorlevel 1 goto failed
set "STAGE=AutoModpack license and source notice"
powershell -NoProfile -Command "$ErrorActionPreference='Stop'; [Net.ServicePointManager]::SecurityProtocol=[Net.SecurityProtocolType]::Tls12; Invoke-WebRequest -UseBasicParsing -Uri 'https://raw.githubusercontent.com/Skidamek/AutoModpack/v4.0.7/LICENSE' -OutFile (Join-Path $env:AM_DIR 'LICENSE-AutoModpack-LGPL-3.0.txt'); @('AutoModpack 4.0.7 (unmodified upstream JAR)','Upstream project: https://github.com/Skidamek/AutoModpack','Release: https://github.com/Skidamek/AutoModpack/releases/tag/v4.0.7','Corresponding upstream source: https://github.com/Skidamek/AutoModpack/tree/v4.0.7','License: GNU LGPL version 3; see LICENSE-AutoModpack-LGPL-3.0.txt and the GPL license in the distribution root.','The JAR retains upstream notices.',('SHA256: '+$env:AM_SHA256)) | Set-Content -Encoding ascii -LiteralPath (Join-Path $env:AM_DIR 'NOTICE-AutoModpack.txt')"
if errorlevel 1 goto failed
if not exist "%AM_FILE%" goto failed
if not exist "%AM_DIR%\LICENSE-AutoModpack-LGPL-3.0.txt" goto failed

set "STAGE=ZIP packaging"
powershell -NoProfile -Command "$ErrorActionPreference='Stop'; Add-Type -AssemblyName System.IO.Compression.FileSystem; [IO.Compression.ZipFile]::CreateFromDirectory($env:DIST,$env:ZIP,[IO.Compression.CompressionLevel]::Optimal,$false)"
if errorlevel 1 goto failed
if not exist "%ZIP%" goto failed

echo.
echo MCBG AUTO PACKAGE COMPLETE
echo DIST: "%DIST%"
echo ZIP:  "%ZIP%"
exit /b 0

:failed
echo.
echo MCBG AUTO PACKAGE FAILED
echo STAGE: %STAGE%
echo Any incomplete output is for diagnosis only. Do not distribute.
exit /b 1
