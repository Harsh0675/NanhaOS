/* keyboard.h - reading keys. */
#ifndef KEYBOARD_H
#define KEYBOARD_H

/* Set up the keyboard controller. Call once before reading keys. */
void keyboard_init(void);

/* Wait for a key press and return its character ('\n' for Enter,
   '\b' for Backspace). Keys with no character are skipped. */
char keyboard_getchar(void);

#endif
