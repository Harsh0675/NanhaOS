/*
 * kernel.c - where the C part of NanhaOS begins.
 * boot.S sets up a stack and then calls kmain().
 */
#include "screen.h"
#include "keyboard.h"
#include "shell.h"

void kmain(void)
{
    screen_init();
    keyboard_init();
    screen_print("Welcome to NanhaOS!\n");
    screen_print("Type 'help' to see what you can do.\n\n");
    shell_run();   /* never returns */
}
