TC ?= /home/appuser/.local/xPacks/@xpack-dev-tools/arm-none-eabi-gcc/15.2.1-1.1.1/.content/bin
CC      := $(TC)/arm-none-eabi-gcc
OBJCOPY := $(TC)/arm-none-eabi-objcopy
OBJDUMP := $(TC)/arm-none-eabi-objdump
SIZE    := $(TC)/arm-none-eabi-size

CPUFLAGS := -mcpu=cortex-m4 -mthumb -mfloat-abi=soft
CFLAGS   := $(CPUFLAGS) -std=c11 -Os -g3 -Wall -Wextra -Werror \
            -Idrivers -Iplatform -Iboard -Iapp -ffreestanding -fno-builtin -fdata-sections -ffunction-sections \
            -ffile-prefix-map=$(CURDIR)=.
LDFLAGS  := $(CPUFLAGS) -nostdlib -T platform/nrf52832.ld \
            -Wl,--gc-sections -Wl,-Map=build/firmware.map

SRCS := platform/startup.c drivers/gpio.c drivers/delay.c drivers/spi_sw.c \
        drivers/i2c_sw.c drivers/gfx.c drivers/font.c drivers/oled_ssd1306.c \
        drivers/kx022.c drivers/battery.c drivers/wdt.c drivers/rtc.c \
        app/clock.c app/button.c app/setmode.c app/pedometer.c app/ui.c \
        app/main.c
OBJS := $(patsubst %.c,build/%.o,$(SRCS))

all: build/firmware.bin build/firmware.hex report

build:
	mkdir -p build
build/platform build/drivers build/app:
	mkdir -p $@

build/%.o: %.c | build/platform build/drivers build/app
	$(CC) $(CFLAGS) -I. -c $< -o $@

build/firmware.elf: $(OBJS) platform/nrf52832.ld | build
	$(CC) $(LDFLAGS) $(OBJS) -o $@

build/firmware.bin: build/firmware.elf
	$(OBJCOPY) -O binary $< $@
build/firmware.hex: build/firmware.elf
	$(OBJCOPY) -O ihex $< $@

report: build/firmware.bin
	$(SIZE) build/firmware.elf

test:
	gcc -std=c11 -Wall -Wextra -Werror -O2 -I. -Idrivers -Iapp -Itests tests/test_main.c \
	    app/clock.c app/button.c app/setmode.c app/pedometer.c \
	    drivers/font.c tests/font_stub.c -o build/tests && ./build/tests

clean:
	rm -rf build

.PHONY: all test clean report
