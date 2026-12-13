/*
 * screen.c - text output.
 *
 * In text mode the screen is 80 columns x 25 rows. Its contents live in
 * memory at address 0xB8000: two bytes per cell, the character and its
 * colour. Writing to that memory changes the screen immediately.
 *
 * Everything printed is also sent to the serial port (COM1). You never see
 * it, but the test script reads it to check that NanhaOS works.
 */
#include <stdint.h>
#include "io.h"
#include "screen.h"

#define WIDTH  80
#define HEIGHT 25
#define COLOR  0x0F                 /* white text on a black background */
#define COM1   0x3F8                /* serial port address */

static volatile uint16_t *const video = (uint16_t *)0xB8000;
static int row = 0;
static int col = 0;

/* One screen cell = character in the low byte, colour in the high byte. */
static uint16_t cell(char c)
{
    return (uint16_t)(uint8_t)c | (uint16_t)(COLOR << 8);
}

/* Move the blinking cursor by telling the video card its position. */
static void move_cursor(void)
{
    uint16_t pos = (uint16_t)(row * WIDTH + col);
    outb(0x3D4, 0x0F); outb(0x3D5, (uint8_t)(pos & 0xFF));
    outb(0x3D4, 0x0E); outb(0x3D5, (uint8_t)(pos >> 8));
}

/* When we run off the bottom, move every line up by one. */
static void scroll(void)
{
    for (int i = 0; i < (HEIGHT - 1) * WIDTH; i++)
        video[i] = video[i + WIDTH];
    for (int i = (HEIGHT - 1) * WIDTH; i < HEIGHT * WIDTH; i++)
        video[i] = cell(' ');
    row = HEIGHT - 1;
}

static void serial_putc(char c)
{
    while ((inb(COM1 + 5) & 0x20) == 0) { }   /* wait until it can send */
    outb(COM1, (uint8_t)c);
}

void screen_init(void)
{
    /* Set COM1 to 38400 baud, 8 data bits, no parity, 1 stop bit. */
    outb(COM1 + 1, 0x00);   /* no interrupts */
    outb(COM1 + 3, 0x80);   /* next two writes set the speed */
    outb(COM1 + 0, 0x03);
    outb(COM1 + 1, 0x00);
    outb(COM1 + 3, 0x03);   /* 8 bits, no parity, 1 stop bit */
    outb(COM1 + 2, 0xC7);   /* enable its small buffer */
    outb(COM1 + 4, 0x0B);
    screen_clear();
}

void screen_clear(void)
{
    for (int i = 0; i < WIDTH * HEIGHT; i++)
        video[i] = cell(' ');
    row = 0;
    col = 0;
    move_cursor();
}

void screen_putc(char c)
{
    if (c == '\n') {                    /* new line */
        col = 0;
        row++;
        serial_putc('\n');
    } else if (c == '\b') {             /* backspace: step back and erase */
        if (col > 0) {
            col--;
            video[row * WIDTH + col] = cell(' ');
            serial_putc('\b');
        }
    } else {                            /* an ordinary character */
        video[row * WIDTH + col] = cell(c);
        serial_putc(c);
        col++;
        if (col == WIDTH) {             /* wrap at the right edge */
            col = 0;
            row++;
        }
    }
    if (row == HEIGHT)
        scroll();
    move_cursor();
}

void screen_print(const char *text)
{
    while (*text)
        screen_putc(*text++);
}
