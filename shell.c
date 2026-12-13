/*
 * shell.c - the command line: read what the user types and run it.
 *
 * There is no C library here (no printf, no strcmp), because the library
 * itself would need an operating system underneath. So we write the few
 * small helpers we need ourselves.
 */
#include <stdint.h>
#include "io.h"
#include "screen.h"
#include "keyboard.h"
#include "calc.h"
#include "shell.h"

#define MAX_LINE 127

/* ---------- small helpers ---------- */

/* Are two strings the same? */
static int same(const char *a, const char *b)
{
    while (*a && *a == *b) { a++; b++; }
    return *a == *b;
}

/* Print a number from 0 to 99 as two digits, e.g. 7 -> "07". */
static void print_2digits(int n)
{
    screen_putc((char)('0' + n / 10));
    screen_putc((char)('0' + n % 10));
}

/* ---------- reading a line ---------- */

static void read_line(char *line)
{
    int len = 0;
    for (;;) {
        char c = keyboard_getchar();
        if (c == '\n') {
            screen_putc('\n');
            line[len] = '\0';
            return;
        } else if (c == '\b') {
            if (len > 0) {             /* never erase the prompt */
                len--;
                screen_putc('\b');
            }
        } else if (len < MAX_LINE) {   /* extra keys are ignored */
            line[len++] = c;
            screen_putc(c);
        }
    }
}

/* ---------- the clock ---------- */

/* The PC's clock chip (CMOS/RTC) keeps time even when the PC is off.
   Write a register number to port 0x70, then read its value from 0x71. */
static uint8_t cmos_read(uint8_t reg)
{
    outb(0x70, reg);
    return inb(0x71);
}

/* The chip often stores numbers as "BCD": 0x45 means 45. */
static int from_bcd(uint8_t v)
{
    return (v >> 4) * 10 + (v & 0x0F);
}

static void cmd_time(void)
{
    while (cmos_read(0x0A) & 0x80) { }   /* wait if the clock is mid-update */
    int sec  = cmos_read(0x00);
    int min  = cmos_read(0x02);
    int hour = cmos_read(0x04);

    uint8_t format = cmos_read(0x0B);
    int pm = hour & 0x80;                /* 12-hour clocks mark PM here */
    hour &= 0x7F;
    if (!(format & 0x04)) {              /* bit 2 clear = BCD numbers */
        sec = from_bcd((uint8_t)sec);
        min = from_bcd((uint8_t)min);
        hour = from_bcd((uint8_t)hour);
    }
    if (!(format & 0x02)) {              /* bit 1 clear = 12-hour clock */
        if (hour == 12) hour = 0;
        if (pm) hour += 12;
    }

    screen_print("The time is ");
    print_2digits(hour); screen_putc(':');
    print_2digits(min);  screen_putc(':');
    print_2digits(sec);
    screen_putc('\n');
}

/* ---------- the other commands ---------- */

static void cmd_help(void)
{
    screen_print("Commands:\n");
    screen_print("  help    - show this list\n");
    screen_print("  clear   - clear the screen\n");
    screen_print("  time    - show the time\n");
    screen_print("  about   - about NanhaOS\n");
    screen_print("  echo    - repeat what you type, e.g. echo hello\n");
    screen_print("  calc    - do a sum, e.g. calc 2 + 3 * 4\n");
    screen_print("  reboot  - restart the computer\n");
}

static void cmd_about(void)
{
    screen_print("NanhaOS 1.0 - a tiny operating system for learning.\n");
    screen_print("Written in C and a little assembly. Runs in 32-bit mode.\n");
}

static void cmd_reboot(void)
{
    screen_print("Restarting...\n");
    /* Ask the keyboard controller to pulse the CPU's reset line.
       (An old PC trick: the keyboard chip happens to be wired to it.) */
    while (inb(0x64) & 0x02) { }         /* wait until it is ready */
    outb(0x64, 0xFE);
    for (;;) __asm__ volatile ("hlt");
}

/* ---------- the main loop ---------- */

static void run_command(char *line)
{
    while (*line == ' ') line++;      /* ignore spaces before the command */

    /* Split the line into the command word and the rest. */
    char *rest = line;
    while (*rest && *rest != ' ') rest++;
    if (*rest == ' ') { *rest = '\0'; rest++; }

    if (line[0] == '\0')          return;   /* empty line: do nothing */
    else if (same(line, "help"))   cmd_help();
    else if (same(line, "clear"))  screen_clear();
    else if (same(line, "time"))   cmd_time();
    else if (same(line, "about"))  cmd_about();
    else if (same(line, "echo"))   { screen_print(rest); screen_putc('\n'); }
    else if (same(line, "calc"))   calc_run(rest);
    else if (same(line, "reboot")) cmd_reboot();
    else {
        screen_print("Unknown command: ");
        screen_print(line);
        screen_print("\nType 'help' to see the commands.\n");
    }
}

void shell_run(void)
{
    char line[MAX_LINE + 1];
    for (;;) {
        screen_print("> ");
        read_line(line);
        run_command(line);
    }
}
