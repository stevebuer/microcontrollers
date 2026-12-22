AS = gpasm
SRC = blinky.asm
TARGET = 12f675

all: 
	$(AS) -p $(TARGET) $(SRC)

clean:
	rm -f *.cod *.hex *.lst

flash:
	picpro program -p /dev/ttyUSB0 -i blinky.hex -t 12F675
