# Toolchain

AS      = arm-none-eabi-as
LD      = arm-none-eabi-ld
OBJCOPY = arm-none-eabi-objcopy

# MCU

CPU     = -mcpu=cortex-m0 -mthumb

# Files

TARGET  = blinky
LINKER  = stm32f030f4.ld
BUILD   = build
SRCS    = src/startup.s src/delay.s src/gpio.s src/uart.s src/main.s
OBJS    = $(SRCS:src/%.s=$(BUILD)/%.o)
INCLUDE = inc/stm32f0_reg.inc
ASFLAGS = $(CPU) -Iinc

all: $(BUILD)/$(TARGET).bin

$(BUILD):
	mkdir -p $@

$(BUILD)/%.o: src/%.s | $(BUILD)
	$(AS) $(ASFLAGS) -o $@ $<

$(BUILD)/gpio.o $(BUILD)/uart.o: $(INCLUDE)

$(BUILD)/$(TARGET).elf: $(OBJS) $(LINKER)
	$(LD) -T $(LINKER) -o $@ $(OBJS)

$(BUILD)/$(TARGET).bin: $(BUILD)/$(TARGET).elf
	$(OBJCOPY) -O binary $< $@

clean:
	rm -rf $(BUILD)
