# NanhaOS

A tiny operating system for learning, written in C and a little assembly.
*Nanha* means "tiny" in Hindi.

It runs in QEMU, a virtual PC, so it cannot harm your real computer.

![NanhaOS running help and calc](screenshot.png)

## Commands
| Command | What it does |
|---|---|
| `help` | List the commands |
| `clear` | Clear the screen |
| `time` | Show the time |
| `about` | About NanhaOS |
| `echo <text>` | Repeat what you type |
| `calc <sum>` | Calculator, e.g. `calc 2 + 3 * 4` |
| `reboot` | Restart the virtual PC |

`calc` handles whole numbers with `+ - * /`, multiplying and dividing first.
Division drops the remainder. There are no brackets. Use the number keys above
the letters; the number pad is not supported. The keyboard layout is US.

## Run it (Windows)
1. Install [QEMU](https://www.qemu.org/download/#windows) in its default
   folder, `C:\Program Files\qemu`.
2. Download [Zig](https://ziglang.org/download/) (tested with 0.17.1), unzip
   it, and add its folder to your `PATH`.
3. Download this project (**Code → Download ZIP**, or `git clone`).
4. In PowerShell, inside the project folder:

       powershell -ExecutionPolicy Bypass -File run.ps1

   The first run builds `nanhaos.elf`, then opens NanhaOS in a window.

Click inside the window to type. `Ctrl+Alt+G` frees the mouse. Close the
window to stop.

### Linux and macOS (not tested)
With `zig` and `qemu-system-i386` installed, these should work:

    zig cc -target x86-freestanding-none -mcpu=i686 -O2 -g0 -ffreestanding -nostdlib -static -fno-pie -fno-stack-protector -fno-sanitize=undefined -Wl,-T,linker.ld -o nanhaos.elf boot.S kernel.c screen.c keyboard.c shell.c calc.c
    qemu-system-i386 -kernel nanhaos.elf -rtc base=localtime

## Make a Windows package
    powershell -ExecutionPolicy Bypass -File package.ps1

This creates `dist\NanhaOS-1.0-windows.zip`. People who unzip it only need QEMU,
then double-click `Start NanhaOS.cmd`.

## After you change the code
    powershell -ExecutionPolicy Bypass -File build.ps1
    powershell -ExecutionPolicy Bypass -File test.ps1

`test.ps1` boots NanhaOS invisibly, types commands and checks the output.

## What happens when it starts
1. QEMU loads `nanhaos.elf` into memory and jumps to `_start`.
2. `boot.S` sets up a stack and calls `kmain`.
3. `kernel.c` prepares the screen and keyboard, then starts the shell.
4. `shell.c` reads a line, runs the command, and repeats.

## Files (good reading order)
| File | What it does |
|---|---|
| `boot.S` | First instructions; the only assembly file |
| `kernel.c` | Start of the C code |
| `screen.c` | Writes text to the screen |
| `io.h` | Talking to hardware ports |
| `keyboard.c` | Reads key presses |
| `shell.c` | The commands |
| `calc.c` | The calculator |
| `linker.ld` | Where the program goes in memory |

## Try it yourself
In `shell.c`, add a `hello` command: write `cmd_hello`, add one `else if`
line in `run_command`, and one line in `cmd_help`. Then build and run.
Pull requests are welcome.

## License
[MIT](LICENSE): free to use, change and share.
