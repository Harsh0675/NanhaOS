# run.ps1 - open NanhaOS in its own QEMU window.
# Click inside the window to type. Press Ctrl+Alt+G to get your mouse back.
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot

$qemu = 'C:\Program Files\qemu\qemu-system-i386w.exe'
if (-not (Test-Path $qemu)) { $qemu = 'qemu-system-i386w' }
if (-not (Test-Path nanhaos.elf)) { & .\build.ps1 }

# -rtc base=localtime makes the virtual clock show your local time.
& $qemu -kernel nanhaos.elf -rtc base=localtime -name NanhaOS
