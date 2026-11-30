#include "shell.h"
#include "reboot.h"
#include "install-constilation.h"
#include "panic.h"

volatile uint16_t* const vga = (volatile uint16_t*)0xB8000;
int pos = 0;

void clear(void) {
    for (int i = 0; i < 80 * 25; i++) {
        vga[i] = (uint16_t)' ' | (0x0F << 8);
    }
    pos = 0;
}

void putchar(char c) {
    if (c == '\n') {
        pos = (pos / 80 + 1) * 80;
    } else if (c == '\b') {
        if (pos > 0) {
            pos--;
            vga[pos] = (uint16_t)' ' | (0x0F << 8);
        }
    } else {
        vga[pos++] = (uint16_t)c | (0x0F << 8);
    }

    if (pos >= 80 * 25) {
        clear();
    }
}


static void print_uint(uint32_t val, int base, int uppercase) {
    char buf[32];
    const char* digits = uppercase ? "0123456789ABCDEF" : "0123456789abcdef";
    int idx = 0;

    if (val == 0) {
        putchar('0');
        return;
    }

    while (val > 0 && idx < (int)sizeof(buf)) {
        buf[idx++] = digits[val % (uint32_t)base];
        val /= (uint32_t)base;
    }

    while (idx > 0) {
        putchar(buf[--idx]);
    }
}

static void print_int(int32_t val) {
    if (val < 0) {
        putchar('-');
        print_uint((uint32_t)(-(val + 1)) + 1, 10, 0);
    } else {
        print_uint((uint32_t)val, 10, 0);
    }
}

void kprintf(const char* fmt, ...) {
    if (!fmt) {
        fmt = "(null)";
    }

    va_list args;
    va_start(args, fmt);

    for (int i = 0; fmt[i] != '\0'; i++) {
        if (fmt[i] != '%' || fmt[i + 1] == '\0') {
            putchar(fmt[i]);
            continue;
        }

        i++;
        switch (fmt[i]) {
            case 'c': {
                char c = (char)va_arg(args, int);
                putchar(c);
                break;
            }
            case 's': {
                const char* s = va_arg(args, const char*);
                if (!s) s = "(null)";
                for (int j = 0; s[j] != '\0'; j++) {
                    putchar(s[j]);
                }
                break;
            }
            case 'd':
            case 'i': {
                int val = va_arg(args, int);
                print_int(val);
                break;
            }
            case 'u': {
                unsigned int val = va_arg(args, unsigned int);
                print_uint(val, 10, 0);
                break;
            }
            case 'x': {
                unsigned int val = va_arg(args, unsigned int);
                print_uint(val, 16, 0);
                break;
            }
            case 'X': {
                unsigned int val = va_arg(args, unsigned int);
                print_uint(val, 16, 1);
                break;
            }
            case '%': {
                putchar('%');
                break;
            }
            default: {
                putchar('%');
                putchar(fmt[i]);
                break;
            }
        }
    }

    va_end(args);
}

int strcmp(const char* a, const char* b) {
    while (*a && (*a == *b)) {
        a++;
        b++;
    }
    return *(const unsigned char*)a - *(const unsigned char*)b;
}

int strncmp(const char* a, const char* b, int n) {
    while (n > 0 && *a && (*a == *b)) {
        a++;
        b++;
        n--;
    }
    if (n == 0) return 0;
    return *(const unsigned char*)a - *(const unsigned char*)b;
}

static const char scancode_ascii[128] = {
    0,  27, '1', '2', '3', '4', '5', '6', '7', '8', '9', '0', '-', '=', '\b',
    '\t', 'q', 'w', 'e', 'r', 't', 'y', 'u', 'i', 'o', 'p', '[', ']', '\n',
    0, 'a', 's', 'd', 'f', 'g', 'h', 'j', 'k', 'l', ';', '\'', '`',
    0, '\\', 'z', 'x', 'c', 'v', 'b', 'n', 'm', ',', '.', '/', 0,
    '*', 0, ' '
};

char getchar(void) {
    while (1) {
        if (inb(0x64) & 1) {
            uint8_t scancode = inb(0x60);
            if (scancode < 128 && scancode_ascii[scancode] != 0) {
                return scancode_ascii[scancode];
            }
        }
    }
}

void kmain(uint32_t magic, multiboot_info_t *mbi) {
    if ((mbi->flags & (1 << 3)) && mbi->mods_count > 0) {
        multiboot_module_t *mod = (multiboot_module_t *)mbi->mods_addr;
        installer_init((uint8_t *)mod->mod_start, mod->mod_end - mod->mod_start);
    }
    char cmd[64];
    int len = 0;
    float version = 1.1;

    kprintf("Booting ConstilationOS...\n");
    kprintf("\n");
    kprintf("Welcome to Constilation OS version 1.1!");
    kprintf(" Initializing starshell...");
    kprintf(" Initializing keyboard input...\n");
    kprintf("Checking version...\n");
    if (version = 1.1) {
	kprintf("Correct version, continuing...\n");
    } else {
	kprintf("Unknown/bad version. Halting CPU...");
	for (;;) {
	    __asm__ volatile("hlt");
	}
    }
    kprintf("\n");

    while (1) {
        char c = getchar();
        if (c == '\n') {
            putchar('\n');
            cmd[len] = '\0';
            if (strcmp(cmd, "help") == 0) {
                kprintf("Current avaliable commands: help, clear, halt, echo, version, reboot, panic, exit, install-constilationos\n");
            } else if (strcmp(cmd, "clear") == 0) {
                clear();
            } else if (strcmp(cmd, "halt") == 0) {
                return;
            } else if (strncmp(cmd, "echo ", 5) == 0) {
		kprintf(cmd + 5);
		putchar('\n');
	    } else if (strcmp(cmd, "echo") == 0) {
		putchar('\n');
	    } else if (strcmp(cmd, "panic") == 0) {
		kpanic();
	    } else if (strcmp(cmd, "version") == 0) {
		kprintf("ConstilationOS version 1.1\n");
	    } else if (strcmp(cmd, "reboot") == 0) {
		kreboot();
	    } else if (strcmp(cmd, "exit") == 0) {
		kprintf("bye");
		for (;;) {
		    __asm__ volatile("hlt");
		}
	    } else if (strcmp(cmd, "install-constilationos") == 0) {
		kinstall();
	    } else if (len > 0) {
		kprintf("Unknown command.\n");
            }
	    len = 0;
	    kprintf("~ ");
        } else if (c == '\b') {
	    if (len > 0) {
	        len--;
		putchar('\b');
            }
	} else if (len < 63) {
		cmd[len++] = c;
		putchar(c);
	}
    }
}

