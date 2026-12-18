CROSS  = arm-none-eabi-
CC     = $(CROSS)gcc
CFLAGS = -mcpu=arm926ej-s -ffreestanding -nostdlib -Wall -Wextra -g -O0 -MMD -MP

SRCS = $(wildcard *.c)
OBJS = boot.o $(SRCS:.c=.o)

all: kernel.elf

kernel.elf: $(OBJS) linker.ld
	$(CC) $(CFLAGS) -nostartfiles -T linker.ld $(OBJS) -o kernel.elf

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

%.o: %.s
	$(CC) $(CFLAGS) -c $< -o $@

run: kernel.elf
	qemu-system-arm -M versatilepb -m 32M -nographic -kernel kernel.elf

clean:
	rm -f *.o *.d *.elf

-include $(OBJS:.o=.d)
