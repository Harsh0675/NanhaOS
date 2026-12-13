# build.ps1 - turn the source files into one bootable program: nanhaos.elf
$ErrorActionPreference = 'Stop'
Set-Location $PSScriptRoot

# Find the Zig compiler: the copy next to this folder, or one on your PATH.
$zig = (Get-ChildItem ..\tools\zig\*\zig.exe -ErrorAction SilentlyContinue |
        Select-Object -First 1).FullName
if (-not $zig) { $zig = 'zig' }

# -target/-mcpu : build for a plain 32-bit PC, not for Windows
# -ffreestanding -nostdlib : there is no operating system or C library under us
# -fno-... : turn off safety extras that need a C library
& $zig cc -target x86-freestanding-none -mcpu=i686 -O2 -g0 `
    -ffreestanding -nostdlib -static -fno-pie -fno-stack-protector -fno-sanitize=undefined `
    -Wall -Wextra `
    "-Wl,-T,linker.ld" -o nanhaos.elf `
    boot.S kernel.c screen.c keyboard.c shell.c calc.c

if ($LASTEXITCODE -ne 0) { throw 'Build failed' }
Write-Host 'Built nanhaos.elf'
