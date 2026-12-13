/*
 * linker.ld - tells the linker where each part of NanhaOS goes in memory.
 * Kernels traditionally load at 1 MiB, above the old BIOS area.
 */
ENTRY(_start)

SECTIONS
{
    . = 1M;

    /* The Multiboot header must come first, so the loader can find it. */
    .text : ALIGN(4K)
    {
        KEEP(*(.multiboot))
        *(.text*)
    }

    .rodata : ALIGN(4K) { *(.rodata*) }   /* read-only text */
    .data   : ALIGN(4K) { *(.data*) }     /* variables with values */
    .bss    : ALIGN(4K) { *(COMMON) *(.bss*) }  /* zeroed variables */
}
