/* screen.h - writing text on the screen (and a copy to the serial port). */
#ifndef SCREEN_H
#define SCREEN_H

void screen_init(void);               /* get the screen and serial port ready */
void screen_clear(void);              /* blank the screen, cursor top-left */
void screen_putc(char c);             /* one character; handles \n and \b */
void screen_print(const char *text);  /* a whole string */

#endif
