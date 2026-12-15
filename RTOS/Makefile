# Usage:  make BOARD=stm32f446re      or      make BOARD=mcxa153
BOARD ?= stm32f446re

ifeq ($(BOARD),stm32f446re)
  CPU := -mcpu=cortex-m4
else ifeq ($(BOARD),mcxa153)
  CPU := -mcpu=cortex-m33
else
  $(error Unknown BOARD '$(BOARD)'. Use stm32f446re or mcxa153)
endif

CROSS := arm-none-eabi-
CC    := $(CROSS)gcc
OBJCOPY := $(CROSS)objcopy
SIZE  := $(CROSS)size

BUILD := build/$(BOARD)
ELF   := $(BUILD)/rtos.elf

SRCS := app/main.c \
        port/cortex_m/startup.c \
        bsp/$(BOARD)/board.c

OBJS := $(SRCS:%.c=$(BUILD)/%.o)

# soft-float on purpose: we are not touching the FPU until we handle
# FPU context switching properly (a later lesson).
CFLAGS  := $(CPU) -mthumb -mfloat-abi=soft \
           -Os -g3 -Wall -Wextra -std=c11 \
           -ffreestanding -ffunction-sections -fdata-sections \
           -Iinclude
LDFLAGS := $(CPU) -mthumb -mfloat-abi=soft \
           -nostdlib -nostartfiles -Wl,--gc-sections \
           -Wl,-Map=$(BUILD)/rtos.map \
           -T bsp/$(BOARD)/memory.ld -T port/cortex_m/sections.ld

all: $(ELF) size

$(ELF): $(OBJS)
	$(CC) $(OBJS) $(LDFLAGS) -o $@

$(BUILD)/%.o: %.c
	@mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

size: $(ELF)
	$(SIZE) $(ELF)

flash: $(ELF)
ifeq ($(BOARD),stm32f446re)
	openocd -f interface/stlink.cfg -f target/stm32f4x.cfg \
	        -c "program $(ELF) verify reset exit"
else
	pyocd flash -t mcxa153 $(ELF)
endif

clean:
	rm -rf build

.PHONY: all size flash clean
