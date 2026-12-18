CROSS  = arm-none-eabi-
CC     = $(CROSS)gcc
CFLAGS = -mcpu=arm926ej-s -ffreestanding -nostdlib -Wall -Wextra -g -O0

all: kernel.elf

kernel.elf: boot.o kernel.o linker.ld
	$(CC) $(CFLAGS) -nostartfiles -T linker.ld boot.o kernel.o -o kernel.elf

boot.o: boot.s
	$(CC) $(CFLAGS) -c boot.s -o boot.o

kernel.o: kernel.c
	$(CC) $(CFLAGS) -c kernel.c -o kernel.o

run: kernel.elf
	qemu-system-arm -M versatilepb -m 32M -nographic -kernel kernel.elf

clean:
	rm -f *.o *.elf
