CC = riscv64-linux-gnu-gcc
OBJCOPY = riscv64-linux-gnu-objcopy
OBJDUMP = riscv64-linux-gnu-objdump

# No FPU (matches WithNoFPU in Rocket config)
CFLAGS = -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany \
         -nostdlib -nostartfiles -ffreestanding -O2 -Wall
LDFLAGS = -T link.ld -nostdlib

# Build with BRINGUP_MODE=1 to skip fence/SPDM/keys (CXL link test only)
ifdef BRINGUP_MODE
CFLAGS += -DBRINGUP_MODE
endif

TARGET = boot_stub

ROM_SIZE = 4096  # bytes, must match BOOT_ROM_WORDS * 8 in rv64_cxl_top.sv

all: $(TARGET).elf $(TARGET).bin $(TARGET).hex $(TARGET).dump

$(TARGET).elf: start.S boot_stub.c link.ld
	$(CC) $(CFLAGS) $(LDFLAGS) start.S boot_stub.c -o $@

$(TARGET).bin: $(TARGET).elf
	$(OBJCOPY) -O binary $< $@
	truncate -s $(ROM_SIZE) $@

$(TARGET).hex: $(TARGET).bin
	$(OBJCOPY) -I binary -O verilog --verilog-data-width=8 --reverse-bytes=8 $< $@

$(TARGET).dump: $(TARGET).elf
	$(OBJDUMP) -d $< > $@

clean:
	rm -f *.elf *.bin *.hex *.dump

.PHONY: all clean
