/* type of a stdlib.h for lnyxos files */

#ifndef SHELL_H
#define SHELL_H

#include <stdint.h>
#include <stdarg.h>
#include "multiboot.h"

extern volatile uint16_t* const vga;
extern int pos;

/* this function clears the screen */
void clear(void);

/* what this function does is basically print the char (char as in character)/text to the screen. */
void putchar(char c);

/* kprintf, just guess what the fuck it does lol */
void kprintf(const char* fmt, ...);

/* for the installer, we have GETCHAR */
char getchar(void);

/* smh related to kprintf and putchar. */
static void print_uint(uint32_t val, int base, int uppercase);
static void print_int(int32_t val);

/* kmain, oh my beloved its js the shell */
void kmain(uint32_t magic, multiboot_info_t *mbi);

/* those 'functions' here are just declarations, you can go into shell.c and see for yourself what they do without comments. */

/* idk what ts does (lmao) */
static inline uint8_t inb(uint16_t port) {
    uint8_t ret;
    __asm__ volatile ("inb %1, %0" : "=a"(ret) : "Nd"(port));
    return ret;
}

#endif
