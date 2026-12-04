@echo off
setlocal
cd /d "%~dp0"

set "VCPKG_COMMIT=ed403b337098c6dab8fbdf4dfdba9ec89612eb27"

if not defined CMAKE_PREFIX_PATH set "CMAKE_PREFIX_PATH=%LOCALAPPDATA%\Qt\6.8.3\msvc2022_64"

where cmake >nul 2>nul || goto failed
where git >nul 2>nul || goto failed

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

cmake -S . -B build ^
 -G "Visual Studio 17 2022" -A x64 ^
 "-DCMAKE_PREFIX_PATH=%CMAKE_PREFIX_PATH%" ^
 "-DCMAKE_TOOLCHAIN_FILE=%CD%\vcpkg\scripts\buildsystems\vcpkg.cmake" ^
 -DVCPKG_TARGET_TRIPLET=x64-windows ^
 -DLauncher_APP_BINARY_NAME=MCBG_CLIENT ^
 "-DLauncher_DISPLAY_NAME=MCBG CLIENT" ^
 -DLauncher_MSA_CLIENT_ID=d546879b-803f-4563-bce9-784c0f4e0e83 ^
 -DLauncher_CURSEFORGE_API_KEY:STRING= ^
 -DLauncher_IMGUR_CLIENT_ID:STRING=

if errorlevel 1 goto failed

cmake --build build --config Release --target PrismLauncher

if errorlevel 1 goto failed
if not exist "build\Release\MCBG_CLIENT.exe" goto failed

echo MCBG PUBLIC BUILD COMPLETE
exit /b 0

:failed
echo MCBG PUBLIC BUILD FAILED
exit /b 1