#include "shell.h"
#include "install-constilation.h"
#include <stddef.h>

static inline void outb(uint16_t port, uint8_t val) {
    __asm__ volatile ("outb %0, %1" : : "a"(val), "Nd"(port));
}

static inline void outw(uint16_t port, uint16_t val) {
    __asm__ volatile ("outw %0, %1" : : "a"(val), "Nd"(port));
}

typedef struct {
    uint32_t start_lba;
    uint32_t sector_count;
} Partitions;

static uint8_t *g_kernel_addr = (uint8_t *)0;
static uint32_t g_kernel_size = 0;

void *memset(void *dest, int val, size_t len) {
    uint8_t *p = (uint8_t *)dest;
    for (size_t i = 0; i < len; i++) {
        p[i] = (uint8_t)val;
    }
    return dest;
}

void ata_write_sector(uint32_t lba, const uint16_t *buffer);

void nuke_partition(uint32_t start_lba, uint32_t sectors_to_wipe) {
    uint16_t zeros[256] = {0};

    for (uint32_t i = 0; i < sectors_to_wipe; i++) {
        ata_write_sector(start_lba + i, zeros);
    }
}

void ata_write_sector(uint32_t lba, const uint16_t *buffer) {
    while (inb(0x1F7) & 0x80);

    outb(0x1F6, 0xE0 | ((lba >> 24) & 0x0F));
    outb(0x1F2, 1);
    outb(0x1F3, (uint8_t)(lba));
    outb(0x1F4, (uint8_t)(lba >> 8));
    outb(0x1F5, (uint8_t)(lba >> 16));
    outb(0x1F7, 0x30);

    while ((inb(0x1F7) & 0x88) != 0x08);

    for (int i = 0; i < 256; i++) {
        outw(0x1F0, buffer[i]);
    }

    outb(0x1F7, 0xE7);
    while (inb(0x1F7) & 0x80);
}

int select_partition(Partitions partitions[], int count, uint32_t *out_lba) {
    kprintf("Pick the partition/drive you'd like to install ConstilationOS on.\n");
    for (int i = 0; i < count; i++) {
        kprintf("[%d] Partition %d (LBA: %u)\n", i + 1, i + 1, partitions[i].start_lba);
    }
    kprintf("Your choice [1-%d]: ", count);

    char c = getchar();
    putchar(c);
    putchar('\n');

    int index = c - '1';
    if (index < 0 || index >= count) {
        kprintf("Unknown/bad partition.\n");
        return 0;
    }

    Partitions target = partitions[index];
    kprintf("Nuking partition %d at LBA %u...\n", index + 1, target.start_lba);
    nuke_partition(target.start_lba, target.sector_count);

    if (out_lba) {
        *out_lba = target.start_lba;
    }
    return 1;
}

void installer_init(uint8_t *kernel_addr, uint32_t kernel_size) {
    g_kernel_addr = kernel_addr;
    g_kernel_size = kernel_size;
}

void cmd_cp_kernel(uint32_t target_lba) {
    if (!g_kernel_addr || g_kernel_size == 0) {
        kprintf("No kernel.bin file found.\n");
        return;
    }

    uint32_t sectors = (g_kernel_size + 511) / 512;
    for (uint32_t i = 0; i < sectors; i++) {
        ata_write_sector(target_lba + i, (uint16_t *)(g_kernel_addr + i * 512));
    }

    kprintf("ConstilationOS installed.\n");
}

void kinstall(void) {
    kprintf("Are you sure you want to install ConstilationOS version 1.1? [y/N]: ");

    char c = getchar();
    putchar(c);
    putchar('\n');

    if (c != 'y' && c != 'Y') {
        kprintf("Aborting...\n");
        return;
    }

    kprintf("Installing ConstilationOS version 1.1...\n");

    Partitions partitions[1] = {
        { .start_lba = 2048, .sector_count = 128 }
    };
    uint32_t chosen_lba = 0;

    if (!select_partition(partitions, 1, &chosen_lba)) {
        return;
    }

    cmd_cp_kernel(chosen_lba);
}
