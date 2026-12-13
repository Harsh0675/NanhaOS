#!/bin/sh
# build.sh - build nanhaos.elf on macOS or Linux (needs zig).
set -e
cd "$(dirname "$0")"
"${ZIG:-zig}" cc -target x86-freestanding-none -mcpu=i686 -O2 -g0 \
    -ffreestanding -nostdlib -static -fno-pie -fno-stack-protector -fno-sanitize=undefined \
    -Wall -Wextra -Wl,-T,linker.ld -o nanhaos.elf \
    boot.S kernel.c screen.c keyboard.c shell.c calc.c
echo "Built nanhaos.elf"
