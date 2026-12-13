#!/bin/sh
# start.sh - open NanhaOS on macOS or Linux. Run it with:  sh start.sh
set -e
cd "$(dirname "$0")"

if ! command -v qemu-system-i386 >/dev/null 2>&1; then
    echo "NanhaOS needs QEMU, a free virtual PC, which was not found."
    echo "  macOS:          brew install qemu"
    echo "  Ubuntu/Debian:  sudo apt install qemu-system-x86"
    exit 1
fi

# The downloaded package already has nanhaos.elf; the source code does not.
[ -f nanhaos.elf ] || sh build.sh

exec qemu-system-i386 -kernel nanhaos.elf -rtc base=localtime -name NanhaOS
