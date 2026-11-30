#include "shell.h"

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

void kreboot(void) {
    /* this just calls the ASM programming language and runs the cli command.  */
    __asm__ volatile ("cli");

    /* this snippet of code is smh related towards rebooting, im too lazy to explain */
    uint8_t temp;
    do {
        temp = inb(0x64);
        if (temp & 0x01) {
            inb(0x60);
        }
    } while (temp & 0x02);

    outb(0x64, 0xFE);

    struct {
        uint16_t limit;
        uint32_t base;
    } __attribute__((packed)) idtr = { 0, 0 };

    __asm__ volatile (
        "lidt %0\n\t"
        "int $0x03"
        : : "m"(idtr)
    );

    /* if the lucky charm the ladybug miraculous granted me didn't work, halt the CPU. */
    for (;;) {
        __asm__ volatile ("hlt");
    }
}
