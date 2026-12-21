TI_HOME    ?= $(HOME)/ti
TOOLCHAIN  = $(TI_HOME)/msp430
GCC_DIR    = $(TOOLCHAIN)/bin
SUPPORT_DIR = $(TOOLCHAIN)/include

CC = $(GCC_DIR)/msp430-elf-gcc
GDB = $(GCC_DIR)/msp430-elf-gdb
AGENT = $(GCC_DIR)/gdb_agent_console
MSPDEBUG = mspdebug

DEVICE = MSP430G2553
FLASH_DEVICE ?= rf2500

SOURCES = app/main.c app/uart.c driver/DHT11_LIB.c
OBJECTS = $(SOURCES:%.c=build/%.o)
TARGET = build/$(DEVICE)
MAP = $(TARGET).map

CFLAGS = -I$(SUPPORT_DIR) -Idriver -mmcu=$(DEVICE) -Og -Wall -Wno-main -g -std=gnu11
LFLAGS = -L$(SUPPORT_DIR) -Wl,-Map,$(MAP),--gc-sections

.PHONY: all clean flash debug

all: $(TARGET).elf

build/%.o: %.c
	mkdir -p $(dir $@)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJECTS)
	$(CC) $(CFLAGS) $(LFLAGS) $(OBJECTS) -o $@

clean:
	$(RM) -r build

flash: $(TARGET).elf
	$(MSPDEBUG) $(FLASH_DEVICE) "prog $(TARGET).elf"

debug: $(TARGET).elf
	$(GDB) -ex "target remote | $(AGENT)" $(TARGET).elf
