/*
 * io.h - talking to hardware through "ports".
 *
 * Old PC hardware (keyboard, clock, serial port, screen cursor) is controlled
 * by reading and writing small numbered ports. C has no word for this, so we
 * use one assembly instruction each: "in" reads a port, "out" writes one.
 */
#ifndef IO_H
#define IO_H

#include <stdint.h>

static inline void outb(uint16_t port, uint8_t value)
{
    __asm__ volatile ("outb %0, %1" : : "a"(value), "Nd"(port));
}

static inline uint8_t inb(uint16_t port)
{
    uint8_t value;
    __asm__ volatile ("inb %1, %0" : "=a"(value) : "Nd"(port));
    return value;
}

#endif
