/*
 * keyboard.c - reading the keyboard by "polling".
 *
 * The keyboard controller has two ports:
 *   0x64  status: bit 0 is 1 when a key code is waiting
 *   0x60  data:   the waiting key code ("scancode")
 * We simply check the status over and over until a key arrives. Real
 * operating systems use interrupts instead, so the CPU can rest meanwhile.
 *
 * A scancode is a number for a physical key, not a letter. Pressing A sends
 * 0x1E; releasing it sends 0x9E (the same number + 0x80).
 */
#include <stdint.h>
#include "io.h"
#include "keyboard.h"

#define LEFT_SHIFT   0x2A
#define RIGHT_SHIFT  0x36
#define RELEASED     0x80

/* Scancode -> character for a US keyboard. 0 means "no character". */
static const char normal[128] = {
    0, 27, '1','2','3','4','5','6','7','8','9','0','-','=','\b',
    '\t','q','w','e','r','t','y','u','i','o','p','[',']','\n',
    0, 'a','s','d','f','g','h','j','k','l',';','\'','`',
    0, '\\','z','x','c','v','b','n','m',',','.','/', 0,
    '*', 0, ' ',
};

static const char shifted[128] = {
    0, 27, '!','@','#','$','%','^','&','*','(',')','_','+','\b',
    '\t','Q','W','E','R','T','Y','U','I','O','P','{','}','\n',
    0, 'A','S','D','F','G','H','J','K','L',':','"','~',
    0, '|','Z','X','C','V','B','N','M','<','>','?', 0,
    '*', 0, ' ',
};

static int shift_down = 0;

/* Wait until the controller can accept another byte from us. */
static void wait_to_send(void)
{
    while (inb(0x64) & 0x02) { }
}

/* Keyboards natively send "set 2" scancodes. The controller can translate
   them into the older "set 1" that our tables use. Do not assume the
   firmware left that switched on: turn it on ourselves. */
void keyboard_init(void)
{
    while (inb(0x64) & 1) inb(0x60);           /* discard leftover bytes */
    wait_to_send(); outb(0x64, 0x20);          /* "give me your settings" */
    while ((inb(0x64) & 1) == 0) { }
    uint8_t config = inb(0x60);
    wait_to_send(); outb(0x64, 0x60);          /* "here are new settings" */
    wait_to_send(); outb(0x60, config | 0x40); /* bit 6 = translate */
}

char keyboard_getchar(void)
{
    for (;;) {
        while ((inb(0x64) & 1) == 0) { }      /* wait for a key code */
        uint8_t code = inb(0x60);

        if (code == LEFT_SHIFT || code == RIGHT_SHIFT) {
            shift_down = 1;
        } else if (code == (LEFT_SHIFT | RELEASED) ||
                   code == (RIGHT_SHIFT | RELEASED)) {
            shift_down = 0;
        } else if (!(code & RELEASED)) {      /* ignore key releases */
            char c = shift_down ? shifted[code] : normal[code];
            if (c != 0 && c != 27 && c != '\t')
                return c;
        }
    }
}
