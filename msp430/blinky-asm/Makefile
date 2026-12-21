TI_HOME ?= $(HOME)/ti
CC = $(TI_HOME)/msp430/bin/msp430-elf-gcc
SUPPORT_DIR = $(TI_HOME)/msp430/include

DEVICE = MSP430G2553
TARGET = blinky

.PHONY: all clean

all: $(TARGET).elf

$(TARGET).elf: blinky.asm
	$(CC) -mmcu=$(DEVICE) -I$(SUPPORT_DIR) -L$(SUPPORT_DIR) \
		-x assembler-with-cpp -nostartfiles -Wl,-e,_main $< -o $@

clean:
	$(RM) $(TARGET).elf

