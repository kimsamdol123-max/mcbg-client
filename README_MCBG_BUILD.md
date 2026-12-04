# MCBG Client - Source Build

MCBG Client is an independent fork of Prism Launcher.

## Requirements

- Windows x64
- Visual Studio 2022 with C++ desktop development
- CMake 3.25 or newer
- Git
- Qt 6.8.3 MSVC 2022 x64, including Qt Network Authorization
- Java development tools required by the upstream build

## Build

Open x64 Native Tools Command Prompt for VS 2022.
Enter the extracted source directory and run BUILD_AUTO_V4.bat.

If Qt is installed elsewhere, set CMAKE_PREFIX_PATH
to your Qt installation before running BUILD_AUTO_V4.bat.

vcpkg commit: ed403b337098c6dab8fbdf4dfdba9ec89612eb27

Output: build/Release/MCBG_CLIENT.exe

## Authentication

Official Microsoft authentication and ownership verification
are required. Offline account launching is disabled.
Minecraft API access has not been approved. Reapplication is planned.

## Licensing

See LICENSE and COPYING.md.
Upstream: https://github.com/PrismLauncher/PrismLauncher

MCBG is not affiliated with or endorsed by Mojang,
Microsoft or Prism Launcher.

This is a pre-release source snapshot.
Build and packaging from a fresh GitHub clone were verified on Windows. Runtime authentication and game launch verification are pending.

