# package.ps1 - make a Windows zip that people can run without building anything.
# They only need QEMU installed.
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot
& .\build.ps1

$folder = 'dist\NanhaOS'
Remove-Item dist -Recurse -Force -ErrorAction SilentlyContinue
New-Item -ItemType Directory -Force $folder | Out-Null
Copy-Item nanhaos.elf, LICENSE $folder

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

1. Install QEMU (free): https://www.qemu.org/download/#windows
   Keep the default folder.
2. Unzip this whole folder.
3. Double-click "Start NanhaOS.cmd".

Click inside the window and type: help
Ctrl+Alt+G gives you your mouse back. Close the window to stop.

Source code: https://github.com/Harsh0675/NanhaOS
'@ | Set-Content "$folder\READ ME FIRST.txt" -Encoding ascii

Compress-Archive -Path $folder -DestinationPath dist\NanhaOS-1.0-windows.zip
Write-Host 'Made dist\NanhaOS-1.0-windows.zip'
