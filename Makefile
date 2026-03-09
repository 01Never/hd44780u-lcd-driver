MCU = atmega328p
PORT = COM7
BAUD = 115200
TARGET = lcd_bm

# Detect OS for compile_commands generation tool
ifeq ($(OS),Windows_NT)
	COMPILE_DB = compiledb make
else
	COMPILE_DB = bear -- make
endif

compile_commands:
	$(COMPILE_DB)

all:
	avr-gcc -I. -DF_CPU=16000000UL -mmcu=$(MCU) -O2 $(TARGET).c -o $(TARGET).out
		# This complies the code
		# -mmcu target microcontroller
		# -o output file
	
	avr-objcopy -O ihex -j.text -j.data $(TARGET).out $(TARGET).hex
		# This converts binary to a format supported by the uploader
		# -O output format
		# -j include only this section ending in .abc
		#  input file
		#  output file

flash: all
	avrdude -c arduino -P $(PORT) -b $(BAUD) -p $(MCU) -D -U flash:w:$(TARGET).hex:i
		# the uploader
		# -c programmer type (Arduino bootloader)
		# -P serial port
		# -b baud rate
		# -p chip type
		# -D disables auto erase (optional, keeps EEPROM)
		# -U write thte hec file to flash

clean:
	rm -f *.out *.hex
