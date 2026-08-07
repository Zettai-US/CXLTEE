CC      := riscv64-linux-gnu-gcc
OBJCOPY := riscv64-linux-gnu-objcopy
OBJDUMP := riscv64-linux-gnu-objdump

ARCH_FLAGS := -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany
FREESTANDING_FLAGS := -nostdlib -nostartfiles -ffreestanding -fno-pie \
                      -fno-stack-protector -fno-asynchronous-unwind-tables \
                      -fno-unwind-tables -Os -Wall -Wextra -Werror
STAGE0_LDFLAGS := -T stage0/link.ld -nostdlib -static -no-pie \
                  -Wl,--build-id=none -Wl,--gc-sections
ROM_SIZE := 4096

# The legacy image remains reproducible for comparison only. It is not a
# production Boot ROM because it is dynamically linked and silently padded.
LEGACY_CFLAGS := $(ARCH_FLAGS) -nostdlib -nostartfiles -ffreestanding -O2 -Wall
LEGACY_LDFLAGS := -T link.ld -nostdlib

.PHONY: all stage0 test-stage0 legacy-boot-stub clean

all: stage0

stage0: stage0.elf stage0.bin stage0.hex stage0.dump

stage0.elf: stage0/start.S stage0/main.c stage0/platform.h stage0/link.ld
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -ffunction-sections \
		-fdata-sections $(STAGE0_LDFLAGS) -Istage0 \
		stage0/start.S stage0/main.c -o $@
	./tools/check_stage0_elf.py $@ 0x80000000 0x80001000

stage0.bin: stage0.elf
	$(OBJCOPY) -O binary $< $@.unpadded
	test $$(wc -c < $@.unpadded) -le $(ROM_SIZE)
	cp $@.unpadded $@
	truncate -s $(ROM_SIZE) $@
	rm -f $@.unpadded

stage0.hex: stage0.bin
	$(OBJCOPY) -I binary -O verilog --verilog-data-width=8 \
		--reverse-bytes=8 $< $@

stage0.dump: stage0.elf
	$(OBJDUMP) -d $< > $@

test-stage0: stage0
	bash tests/test_stage0_layout.sh

legacy-boot-stub: boot_stub.elf boot_stub.bin boot_stub.hex boot_stub.dump

boot_stub.elf: start.S boot_stub.c sha256_hmac.c install_key.h link.ld
	$(CC) $(LEGACY_CFLAGS) $(LEGACY_LDFLAGS) \
		start.S boot_stub.c sha256_hmac.c -o $@

boot_stub.bin: boot_stub.elf
	$(OBJCOPY) -O binary $< $@
	truncate -s $(ROM_SIZE) $@

boot_stub.hex: boot_stub.bin
	$(OBJCOPY) -I binary -O verilog --verilog-data-width=8 \
		--reverse-bytes=8 $< $@

boot_stub.dump: boot_stub.elf
	$(OBJDUMP) -d $< > $@

clean:
	rm -f stage0.elf stage0.bin stage0.bin.unpadded stage0.hex stage0.dump
	rm -f boot_stub.elf boot_stub.bin boot_stub.hex boot_stub.dump
