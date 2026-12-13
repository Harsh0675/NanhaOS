/*
 * calc.c - whole-number calculator with + - * /
 *
 * Multiply and divide happen before add and subtract. We get that by
 * reading a sum at two levels:
 *     sum  = term, then any number of "+ term" or "- term"
 *     term = number, then any number of "* number" or "/ number"
 * For 2 + 3 * 4 the sum reads the term "2", sees "+", then asks for the
 * next term, which is all of "3 * 4".
 *
 * Numbers are 32-bit, from -2147483648 to 2147483647. We check every step:
 * a wrong answer is worse than none, and in NanhaOS an impossible division
 * would crash and restart the machine.
 */
#include <stdint.h>
#include "screen.h"
#include "calc.h"

enum problem { NONE, BAD_INPUT, DIVIDE_BY_ZERO, TOO_BIG };

static const char *pos;          /* the next character to read */
static enum problem problem;     /* the first thing that went wrong */

static void fail(enum problem p)
{
    if (problem == NONE)
        problem = p;
}

/* Skip spaces, then show the next character without using it up. */
static char peek(void)
{
    while (*pos == ' ')
        pos++;
    return *pos;
}

/* Read a number, which may start with a minus sign. */
static int32_t number(void)
{
    int negative = 0;
    if (peek() == '-') {
        negative = 1;
        pos++;
    }
    if (peek() < '0' || peek() > '9') {
        fail(BAD_INPUT);
        return 0;
    }

    /* Build it as a negative number: the negative side holds one more
       value than the positive side, so -2147483648 fits too. */
    int32_t value = 0;
    while (*pos >= '0' && *pos <= '9') {
        if (__builtin_mul_overflow(value, 10, &value) ||
            __builtin_sub_overflow(value, *pos - '0', &value))
            fail(TOO_BIG);
        pos++;
    }
    if (!negative && __builtin_sub_overflow(0, value, &value))
        fail(TOO_BIG);
    return value;
}

static int32_t term(void)
{
    int32_t a = number();
    while (problem == NONE && (peek() == '*' || peek() == '/')) {
        char op = *pos++;
        int32_t b = number();
        if (problem != NONE)
            break;
        if (op == '*') {
            if (__builtin_mul_overflow(a, b, &a))
                fail(TOO_BIG);
        } else if (b == 0) {
            fail(DIVIDE_BY_ZERO);
        } else if (a == INT32_MIN && b == -1) {
            fail(TOO_BIG);
        } else {
            a /= b;                     /* the remainder is dropped */
        }
    }
    return a;
}

static int32_t sum(void)
{
    int32_t a = term();
    while (problem == NONE && (peek() == '+' || peek() == '-')) {
        char op = *pos++;
        int32_t b = term();
        if (problem != NONE)
            break;
        if (op == '+' ? __builtin_add_overflow(a, b, &a)
                      : __builtin_sub_overflow(a, b, &a))
            fail(TOO_BIG);
    }
    return a;
}

/* Turn a number into characters on screen. */
static void print_number(int32_t n)
{
    char digits[10];
    int count = 0;
    uint32_t u = (uint32_t)n;

    if (n < 0) {
        screen_putc('-');
        u = 0u - u;
    }
    do {                                /* digits come out last-first */
        digits[count++] = (char)('0' + u % 10);
        u /= 10;
    } while (u > 0);
    while (count > 0)
        screen_putc(digits[--count]);
}

void calc_run(const char *text)
{
    pos = text;
    problem = NONE;
    int32_t answer = sum();
    if (peek() != '\0')                 /* leftover characters */
        fail(BAD_INPUT);

    if (problem == DIVIDE_BY_ZERO) {
        screen_print("Cannot divide by zero\n");
    } else if (problem == TOO_BIG) {
        screen_print("Number too big\n");
    } else if (problem == BAD_INPUT) {
        screen_print("Usage: calc 2 + 3 * 4\n");
    } else {
        screen_print("= ");
        print_number(answer);
        screen_putc('\n');
    }
}
