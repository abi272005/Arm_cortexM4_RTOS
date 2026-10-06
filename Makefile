CC = arm-none-eabi-gcc
CFLAGS = -mcpu=cortex-m4 -mthumb -g -O0 -Wall
LDFLAGS = -T linker.ld -nostdlib

SRCS = src/main.c src/startup.c src/pend_sv.s
OBJS = main.o startup.o pend_sv.o

all: rtos_demo.elf

rtos_demo.elf: $(SRCS)
	$(CC) $(CFLAGS) -c src/main.c -o main.o
	$(CC) $(CFLAGS) -c src/startup.c -o startup.o
	$(CC) $(CFLAGS) -c src/pend_sv.s -o pend_sv.o
	$(CC) $(LDFLAGS) $(OBJS) -o rtos_demo.elf

clean:
	rm -f *.o rtos_demo.elf

qemu: all
	killall -9 qemu-system-arm 2>/dev/null || true
	qemu-system-arm -M netduinoplus2 -cpu cortex-m4 -kernel rtos_demo.elf -s -S

.PHONY: all clean qemu
