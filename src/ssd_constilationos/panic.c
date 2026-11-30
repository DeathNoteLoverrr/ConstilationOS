#include "shell.h"
#include "panic.h"

/* functions and other stuff */

/* this function is for when there is a kernel panic basically for when a file calls kpanic.*/
__attribute__((noreturn)) void kpanic(void) {
	__asm__ volatile("cli");

	kprintf("KERNEL PANIC -: Please reboot your PC\n");

	for (;;) {
		__asm__ volatile("hlt");
	}
}
