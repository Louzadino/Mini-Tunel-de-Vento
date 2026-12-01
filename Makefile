MCU      = atmega328p
F_CPU    = 16000000UL
PORT     = /dev/ttyACM0
BAUD     = 115200

CC       = avr-gcc
OBJCOPY  = avr-objcopy
AVRDUDE  = avrdude

CFLAGS   = -mmcu=$(MCU) -DF_CPU=$(F_CPU) -Os -Wall -Wextra -std=c11 -Iinclude
BUILD    = build
TARGET   = $(BUILD)/wind_tunnel_test

SRCS     = src/main.c \
           src/pwm_timer0.c \
           src/fan_l298n.c \
           src/pwm_timer1.c \
           src/servo_s4303r.c

OBJS     = $(patsubst src/%.c,$(BUILD)/%.o,$(SRCS))

all: $(TARGET).hex

$(BUILD)/%.o: src/%.c
	@mkdir -p $(BUILD)
	$(CC) $(CFLAGS) -c $< -o $@

$(TARGET).elf: $(OBJS)
	$(CC) $(CFLAGS) $^ -o $@

$(TARGET).hex: $(TARGET).elf
	$(OBJCOPY) -O ihex -R .eeprom $< $@

flash: $(TARGET).hex
	$(AVRDUDE) -c arduino -p $(MCU) -P $(PORT) -b $(BAUD) -U flash:w:$<:i

clean:
	rm -rf $(BUILD)

.PHONY: all flash clean