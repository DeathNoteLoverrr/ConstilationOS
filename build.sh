#!/usr/bin/env bash

set -e

CFLAGS="-m32 -ffreestanding -fno-builtin -O2 -Wall -Wextra"

echo "===================================================================="
echo "Building ConstilationOS kernel..."

nasm -f elf32 src/cdrom_constilationos/kernel.asm -o ./kernel.o
cd src/cdrom_constilationos/
gcc $CFLAGS -c shell.c -o ../../shell.o
gcc $CFLAGS -c panic.c -o ../../panic.o
gcc $CFLAGS -c install-constilation.c -o ../../install-constilation.o
gcc $CFLAGS -c reboot.c -o ../../reboot.o
cd ../..
ld -m elf_i386 -T linker.ld kernel.o shell.o panic.o reboot.o install-constilation.o -o kernel.bin

nasm -f elf32 src/ssd_constilationos/kernel.asm -o ./ssd_kernel.o
cd  src/ssd_constilationos/
gcc $CFLAGS -c shell.c -o ../../ssd_shell.o
gcc $CFLAGS -c panic.c -o ../../ssd_panic.o
gcc $CFLAGS -c reboot.c -o ../../ssd_reboot.o
cd ../..
ld -m elf_i386 -T linker.ld ssd_kernel.o ssd_shell.o ssd_panic.o ssd_reboot.o -o ssd_kernel.bin

echo "Done."
sleep 0.3
echo

echo "Copying kernel files.."
cp kernel.bin iso/boot/constkernel.bin
cp ssd_kernel.bin iso/boot/constilationkernel.bin

echo "Done."
sleep 0.3
echo

echo "Making ISO.."
grub-mkrescue -o ConstilationOS.iso iso

echo "Done."
sleep 0.3
echo

echo "Cleaning up..."
rm -rfv ./*.o

echo "Made ISO succesfully (or probably not idk man)"
echo "================================================================="
