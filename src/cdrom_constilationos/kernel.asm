; multiboot shit so the kernel actually works

MAGIC    equ 0x1BADB002
FLAGS    equ 0x0
CHECKSUM equ -(MAGIC + FLAGS)

section .multiboot
align 4
    dd MAGIC
    dd FLAGS
    dd CHECKSUM

section .text
; make _start a global function
global _start
extern kmain

_start:
    cli
    mov esp, stack_top

    ; push multiboot (while being fucked by an trans femboy) arguments for kmain(uint32_t magic, multiboot_info_t *mbi)
    push ebx
    push eax

    ; call function kmain from shell.c  file
    call kmain
    add esp, 8

    jmp .hang

.hang:
    ; halt the CPU.
    hlt
    ; if something interrupts the halt jump back to .hang
    jmp .hang

; reserves 16 KB of RAM for tha kernel
section .bss
align 16
stack_bottom:
    resb 16384
stack_top:

