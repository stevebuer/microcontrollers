PROJECT = blinky-c
BUILD = build

include cmsis.mk

MCU=STM32F030x6

C_SOURCES = src/gpio.c src/uart.c src/main.c
ASM_SOURCES = src/startup.s
LINKER_SCRIPT = stm32f030f4.ld

CC      = arm-none-eabi-gcc
AS      = arm-none-eabi-as
LD      = arm-none-eabi-ld
OBJCOPY = arm-none-eabi-objcopy
OBJDUMP = arm-none-eabi-objdump

CPU = -mcpu=cortex-m0 -mthumb
CFLAGS += $(CPU) -O2 -ffreestanding -nostdlib -Wall -I./CMSIS/Include -I./Device
LDFLAGS = $(CPU) -T $(LINKER_SCRIPT) -nostdlib

OBJ = $(C_SOURCES:src/%.c=$(BUILD)/%.o) $(ASM_SOURCES:src/%.s=$(BUILD)/%.o)

all: $(BUILD)/$(PROJECT).bin

$(BUILD):
	mkdir -p $@

$(BUILD)/%.o: src/%.c | $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(BUILD)/startup.o: $(ASM_SOURCES) | $(BUILD)
	$(CC) $(CPU) -c $< -o $@

$(BUILD)/$(PROJECT).elf: $(OBJ)
	$(CC) $(LDFLAGS) $(OBJ) -o $@

$(BUILD)/$(PROJECT).bin: $(BUILD)/$(PROJECT).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(BUILD)

dump:
	$(OBJDUMP) -d $(BUILD)/$(PROJECT).elf > $(BUILD)/$(PROJECT).lst
