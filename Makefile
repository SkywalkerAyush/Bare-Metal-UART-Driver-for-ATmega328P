# Makefile for AVR Bare-Metal on Windows

# --- Project Configuration ---
TARGET = uart_driver
MCU = atmega328p
F_CPU = 16000000UL
PORT = COM6 # <-- CHANGE THIS to your Arduino's COM port
BAUD_RATE = 9600 # Standardized to 9600 bps

# --- Toolchain ---
CC = avr-gcc
OBJCOPY = avr-objcopy
AVRDUDE = avrdude

# --- Source Files ---
SOURCES = main.c uart_driver.c ring_buffer.c

# --- Build Flags ---
# ADDED -DBAUD=$(BAUD_RATE) TO THIS LINE
CFLAGS = -Wall -g -Os -mmcu=$(MCU) -DF_CPU=$(F_CPU) -DBAUD=$(BAUD_RATE)
LDFLAGS = -mmcu=$(MCU)

# --- Build Rules ---
all: $(TARGET).hex

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex $< $@

$(TARGET).elf: $(SOURCES)
	$(CC) $(CFLAGS) $(LDFLAGS) $^ -o $@

# --- Utility Rules ---
flash: all
	$(AVRDUDE) -p $(MCU) -c arduino -P $(PORT) -b 115200 -U flash:w:$(TARGET).hex

clean:
	del /f $(TARGET).elf $(TARGET).hex