ARM_CC  = arm-none-eabi-gcc
HOST_CC = gcc

CFLAGS  = -mcpu=cortex-m3 -mthumb -std=c99 -O2 -Wall -Wextra -Iinclude -ffreestanding -nostdlib
LDFLAGS = -T lib/link.ld -Llib -lbsp -nostdlib -Wl,--gc-sections -Wl,--print-memory-usage

SHM_CFG  = config/shared_vars.json
SHM_GEN  = include/shared_mem.h src/shared_mem.c
SRCS     = $(filter-out src/shared_mem.c, $(wildcard src/*.c)) src/shared_mem.c
OBJS     = $(SRCS:.c=.o)
TARGET   = firmware.elf

.PHONY: all clean run

all: $(SHM_GEN) $(TARGET)

$(SHM_GEN): $(SHM_CFG) scripts/gen_shared_mem.py
	python3 scripts/gen_shared_mem.py

$(TARGET): $(OBJS)
	$(ARM_CC) $(OBJS) -o $@ $(LDFLAGS)

%.o: %.c $(SHM_GEN)
	$(ARM_CC) $(CFLAGS) -c $< -o $@


# Lancement QEMU relié au Docker Boîte Noire (UART0:4444, UART1:4445, UDP:8080 & Secret:9999)
run: $(TARGET)
	qemu-system-arm -M mps2-an385 -cpu cortex-m3 -kernel $(TARGET) \
		-serial tcp::4444,server,nowait \
		-serial tcp::4445,server,nowait \
		-serial file:qemu_uart2.log \
		-nic user,model=lan9118,hostfwd=udp::8080-:8080,hostfwd=udp::9999-:9999 \
		-nographic

clean:
	rm -f src/*.o $(TARGET)