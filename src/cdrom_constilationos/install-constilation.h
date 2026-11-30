#ifndef INSTALL_CONSTILATION_H
#define INSTALL_CONSTILATION_H

/* declaration for kinstall() function */
void kinstall(void);

/* declaration for installer_init */
void installer_init(uint8_t *kernel_addr, uint32_t kernel_size);

/* declaration for cmd_cp_kernel */
void cmd_cp_kernel(uint32_t target_lba);

#endif
