CC      := riscv64-linux-gnu-gcc
OBJCOPY := riscv64-linux-gnu-objcopy
OBJDUMP := riscv64-linux-gnu-objdump
HOST_CC ?= cc

ARCH_FLAGS := -march=rv64imac_zicsr_zifencei -mabi=lp64 -mcmodel=medany
FREESTANDING_FLAGS := -nostdlib -nostartfiles -ffreestanding -fno-pie \
                      -fno-stack-protector -fno-asynchronous-unwind-tables \
                      -fno-unwind-tables -Os -Wall -Wextra -Werror
STAGE0_LDFLAGS := -T stage0/link.ld -nostdlib -static -no-pie \
                  -Wl,--build-id=none -Wl,--gc-sections
ROM_SIZE := 4096
HW_STAGE0_HEX := ../hardware_test_design/common/rv64/stage0.hex

# The legacy image remains reproducible for comparison only. It is not a
# production Boot ROM because it is dynamically linked and silently padded.
LEGACY_CFLAGS := $(ARCH_FLAGS) -nostdlib -nostartfiles -ffreestanding -O2 -Wall
LEGACY_LDFLAGS := -T link.ld -nostdlib

.PHONY: all stage0 test-stage0 test-stage1 stage1-host-test \
	stage1-rv64-check stage1-pmp-backend-test legacy-boot-stub clean

all: stage0

stage0: stage0.elf stage0.bin stage0.hex stage0.dump $(HW_STAGE0_HEX)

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

$(HW_STAGE0_HEX): stage0.hex
	cp $< $@

test-stage0: stage0
	bash tests/test_stage0_layout.sh

stage1/build:
	mkdir -p $@

stage1/build/test_stage1_verify: stage1/src/sb_sha384.c \
		stage1/src/sb_stage1.c stage1/test/test_stage1_verify.c \
		stage1/include/sb_stage1.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror \
		-fsanitize=address,undefined -fno-omit-frame-pointer \
		-Istage1/include stage1/src/sb_sha384.c stage1/src/sb_stage1.c \
		stage1/test/test_stage1_verify.c -o $@

stage1/build/test_sb_pmp: stage1/src/sb_pmp.c \
		stage1/test/test_sb_pmp.c stage1/include/sb_pmp.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror \
		-fsanitize=address,undefined -fno-omit-frame-pointer \
		-Istage1/include stage1/src/sb_pmp.c \
		stage1/test/test_sb_pmp.c -o $@

stage1/build/test_sb_trust_mmio: stage1/test/test_sb_trust_mmio.c \
		stage1/include/sb_trust_mmio.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror -Istage1/include $< -o $@

stage1/build/test_sb_attestation_transport: \
		stage1/src/sb_attestation_transport.c \
		stage1/test/test_sb_attestation_transport.c \
		stage1/include/sb_attestation_transport.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror \
		-fsanitize=address,undefined -fno-omit-frame-pointer \
		-Istage1/include stage1/src/sb_attestation_transport.c \
		stage1/test/test_sb_attestation_transport.c -o $@

stage1-host-test: stage1/build/test_stage1_verify stage1/build/test_sb_pmp \
		stage1/build/test_sb_trust_mmio \
		stage1/build/test_sb_attestation_transport
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_stage1_verify
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_pmp
	stage1/build/test_sb_trust_mmio
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_attestation_transport

stage1/build/sb_sha384.rv64.o: stage1/src/sb_sha384.c \
		stage1/include/sb_stage1.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_stage1.rv64.o: stage1/src/sb_stage1.c \
		stage1/include/sb_stage1.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_pmp.rv64.o: stage1/src/sb_pmp.c \
		stage1/include/sb_pmp.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_pmp_riscv.rv64.o: stage1/src/sb_pmp_riscv.c \
		stage1/include/sb_pmp.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_attestation_transport.rv64.o: \
		stage1/src/sb_attestation_transport.c \
		stage1/include/sb_attestation_transport.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1-rv64-check: stage1/build/sb_sha384.rv64.o \
		stage1/build/sb_stage1.rv64.o stage1/build/sb_pmp.rv64.o \
		stage1/build/sb_pmp_riscv.rv64.o \
		stage1/build/sb_attestation_transport.rv64.o

stage1-pmp-backend-test:
	bash stage1/test/test_pmp_rv64_backend.sh

test-stage1: stage1-host-test stage1-rv64-check stage1-pmp-backend-test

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
	rm -rf stage1/build
