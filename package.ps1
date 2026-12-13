# package.ps1 - make one zip for Windows, macOS and Linux. No building needed.
# They only need QEMU installed.
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
& .\build.ps1

$folder = 'dist\NanhaOS'
Remove-Item dist -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force $folder | Out-Null
Copy-Item nanhaos.elf, LICENSE, start.sh $folder

# The file people double-click. %~dp0 means "the folder this file is in".
@'
@echo off
set "QEMU=%ProgramFiles%\qemu\qemu-system-i386w.exe"
if exist "%QEMU%" goto run
echo NanhaOS needs QEMU, a free virtual PC, which was not found.
echo Install it from https://www.qemu.org/download/#windows
echo in its default folder, then double-click this file again.
pause
exit /b 1
:run
start "" "%QEMU%" -kernel "%~dp0nanhaos.elf" -rtc base=localtime -name NanhaOS
'@ | Set-Content "$folder\Start NanhaOS.cmd" -Encoding ascii

@'
NanhaOS 1.0 - a tiny operating system for learning

You need QEMU, a free virtual PC. Unzip this whole folder first.

WINDOWS
  1. Install QEMU: https://www.qemu.org/download/#windows (default folder)
  2. Double-click "Start NanhaOS.cmd"

MACOS
  1. In Terminal: brew install qemu     (Homebrew: https://brew.sh)
  2. Type "sh " (with the space), drag start.sh into Terminal, press Enter

LINUX (Ubuntu/Debian)
  1. sudo apt install qemu-system-x86
  2. sh start.sh

Click inside the window and type: help
Ctrl+Alt+G gives you your mouse back. Close the window to stop.

Source code: https://github.com/Harsh0675/NanhaOS
'@ | Set-Content "$folder\READ ME FIRST.txt" -Encoding ascii

Compress-Archive -Path $folder -DestinationPath dist\NanhaOS-1.0.zip
Write-Host 'Made dist\NanhaOS-1.0.zip'
