MCU    = atmega328p
PORT   = COM7
BAUD   = 115200
TARGET = lcd_bm

# Every .c file that belongs in the build
SRCS = lcd_bm.c \
       lcd.c    \
       gpio.c

# Derive object file names: lcd_bm.c → lcd_bm.o, etc.
OBJS = $(SRCS:.c=.o)

# Flags shared by every compile step
CFLAGS = -I. -DF_CPU=16000000UL -mmcu=$(MCU) -O2

# Detect OS for compile_commands generation tool
ifeq ($(OS),Windows_NT)
	COMPILE_DB = compiledb make
else
	COMPILE_DB = bear -- make
endif

# ── Top-level target ───────────────────────────────────────────────────────────

all: $(TARGET).hex

compile_commands:
	$(COMPILE_DB) all

# ── Link: combine all .o files into one .out ──────────────────────────────────

$(TARGET).out: $(OBJS)
	avr-gcc $(CFLAGS) $^ -o $@
	# $^ expands to every prerequisite (all .o files)
	# This is the link step — it joins the compiled units into one binary

# ── Compile: turn each .c into a .o ──────────────────────────────────────────

%.o: %.c
	avr-gcc $(CFLAGS) -c $< -o $@
	# -c  compile only, do not link
	# $<  the single .c file being compiled (one at a time)
	# $@  the .o output file

# ── Hex: convert the linked binary to Intel HEX for the programmer ────────────

$(TARGET).hex: $(TARGET).out
	avr-objcopy -O ihex -j .text -j .data $< $@
	# -O ihex   output format understood by avrdude
	# -j .text  include the program code section
	# -j .data  include initialised variables section

# ── Flash: build then upload ──────────────────────────────────────────────────

flash: all
	avrdude -c arduino -P $(PORT) -b $(BAUD) -p $(MCU) -D -U flash:w:$(TARGET).hex:i
	# -c arduino  use the Arduino bootloader protocol
	# -P          serial port
	# -b          baud rate
	# -p          target chip
	# -D          skip auto-erase (preserves EEPROM)
	# -U          write the hex file to flash memory

# ── Clean ─────────────────────────────────────────────────────────────────────

clean:
	rm -f *.out *.hex *.o
	# Also removes .o files now that we generate them
