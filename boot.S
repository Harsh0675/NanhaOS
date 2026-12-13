/*
 * boot.S - the very first code of NanhaOS that runs.
 *
 * We do not write our own bootloader. QEMU (and GRUB on a real PC) know a
 * standard called "Multiboot": if our program starts with a special header,
 * they load it into memory and jump to _start for us, already in 32-bit mode.
 */

/* --- The Multiboot header: three magic numbers the loader looks for --- */
.set MAGIC,    0x1BADB002          /* "I am a Multiboot kernel" */
.set FLAGS,    0x00000003          /* align modules + give memory info */
.set CHECKSUM, -(MAGIC + FLAGS)    /* the three numbers must add up to 0 */

.section .multiboot, "a"
.align 4
.long MAGIC
.long FLAGS
.long CHECKSUM

/* --- A stack: C code needs one for local variables and function calls --- */
.section .bss
.align 16
stack_bottom:
.skip 16384                        /* 16 KiB */
stack_top:                         /* the stack grows downwards */

/* --- The entry point --- */
.section .text
.global _start
_start:
    mov $stack_top, %esp           /* point the stack pointer at our stack */
    call kmain                     /* jump into C (kernel.c) */

    /* kmain should never return. If it does, stop the CPU forever. */
hang:
    cli                            /* ignore interrupts */
    hlt                            /* sleep */
    jmp hang
