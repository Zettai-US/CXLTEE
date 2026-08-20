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
STAGE1_LDFLAGS := -T stage1/link.ld -nostdlib -static -no-pie \
                  -Wl,--build-id=none -Wl,--gc-sections
RUNTIME_LDFLAGS := -T runtime/link.ld -nostdlib -static -no-pie \
                   -Wl,--build-id=none -Wl,--gc-sections
ROM_SIZE := 4096
STAGE1_TCM_SIZE := 131072
RUNTIME_SIZE := 262144
HW_STAGE0_HEX := ../hardware_test_design/common/rv64/stage0.hex
HW_STAGE1_HEX := ../hardware_test_design/common/rv64/stage1.hex
BEARSSL := gpu_verifier/third_party/BearSSL
BEARSSL_LIB := $(BEARSSL)/build/libbearssl.a
BEARSSL_RV64_LIB := cc_host/build-rv64/libbearssl.a
BAREMETAL_INC := baremetal/include
BAREMETAL_STRING := baremetal/src/bm_string.c
COMMON_INC := include
RUNTIME_CC_SOURCES := $(wildcard cc_host/src/*.c)
RUNTIME_GV_SOURCES := $(wildcard gpu_verifier/src/*.c)
RUNTIME_PLATFORM_SOURCES := stage1/src/sb_attestation_transport.c \
	stage1/src/sb_entropy.c stage1/src/sb_sdm_mailbox.c \
	stage1/src/sb_sdm_rng.c stage1/src/sb_sdm_signer.c \
	stage1/src/sb_cc_platform.c
RUNTIME_SOURCES := runtime/start.S runtime/main.c runtime/admission.c \
	runtime/gpu_profile.c runtime/device_identity.c runtime/spdm_chain.c \
	runtime/producer_key.c \
	runtime/generated/cxltee_gpu_profile.c \
	runtime/generated/cxltee_device_identity.c \
	$(RUNTIME_PLATFORM_SOURCES) $(RUNTIME_CC_SOURCES) \
	$(RUNTIME_GV_SOURCES) $(BAREMETAL_STRING)

.PHONY: all stage0 stage1-image runtime-image runtime-layout-test \
	test-stage0 test-stage1 stage1-host-test \
	stage1-rv64-check stage1-pmp-backend-test stage1-profile \
	stage1-profile-test stage1-runtime-profile \
	stage1-runtime-profile-test stage1-runtime-image-test \
	runtime-gpu-profile runtime-gpu-profile-test runtime-host-test \
	runtime-device-identity runtime-device-identity-test \
	clean

all: stage0 stage1-image runtime-image

# Provisioning is deliberately explicit: these values must come from the
# deployment's audited Altera root and signed RIM policy, never a test fixture.
stage1-profile:
	test -n "$(SDM_ROOT_DER)"
	test -n "$(SDM_DEVICE_STATE_EXPECTED)"
	test -n "$(SDM_DEVICE_STATE_MASK)"
	test -n "$(SDM_VALIDATION_DATE)"
	python3 tools/generate_sdm_profile.py \
		--root-der "$(SDM_ROOT_DER)" \
		--device-state-expected "$(SDM_DEVICE_STATE_EXPECTED)" \
		--device-state-mask "$(SDM_DEVICE_STATE_MASK)" \
		--validation-date "$(SDM_VALIDATION_DATE)" \
		--output stage1/generated/sb_sdm_root_profile.c

stage1-profile-test:
	python3 tests/test_generate_sdm_profile.py

stage1-runtime-profile:
	test -n "$(RUNTIME_PROFILE_CONFIG)"
	python3 tools/generate_runtime_profile.py \
		--config "$(RUNTIME_PROFILE_CONFIG)" \
		--output stage1/generated/sb_runtime_profile.c

stage1-runtime-profile-test:
	python3 tests/test_generate_runtime_profile.py

stage1-runtime-image-test:
	python3 tests/test_build_runtime_image.py

runtime-gpu-profile:
	test -n "$(GPU_PROFILE_CONFIG)"
	python3 tools/generate_gpu_profile.py \
		--config "$(GPU_PROFILE_CONFIG)" \
		--output runtime/generated/cxltee_gpu_profile.c

runtime-gpu-profile-test:
	python3 tests/test_generate_gpu_profile.py

runtime-device-identity:
	test -n "$(DEVICE_IDENTITY_CONFIG)"
	python3 tools/generate_device_identity.py \
		--config "$(DEVICE_IDENTITY_CONFIG)" \
		--output runtime/generated/cxltee_device_identity.c

runtime-device-identity-test:
	python3 tests/test_generate_device_identity.py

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

STAGE1_IMAGE_SOURCES := stage1/start.S stage1/main.c \
	stage1/src/sb_sha384.c stage1/src/sb_sdm_measurements.c \
	stage1/src/sb_sdm_root_evidence.c \
	stage1/src/sb_sdm_mailbox.c stage1/src/sb_sdm_spdm_transport.c \
	stage1/src/sb_sdm_rng.c stage1/src/sb_sdm_flash.c \
	stage1/src/sb_stage1.c stage1/src/sb_pmp.c \
	stage1/src/sb_pmp_riscv.c stage1/src/sb_runtime_profile.c \
	stage1/src/sb_runtime_admit.c \
	stage1/src/sb_spdm_requester.c \
	stage1/src/sb_spdm_cert_chain.c \
	stage1/src/sb_spdm_measurement_auth.c \
	stage1/src/sb_sdm_root_verify.c \
	stage1/generated/sb_sdm_root_profile.c \
	stage1/generated/sb_runtime_profile.c $(BAREMETAL_STRING)

stage1-image: stage1.elf stage1.bin stage1.hex stage1.dump $(HW_STAGE1_HEX)

stage1.elf: $(STAGE1_IMAGE_SOURCES) $(BEARSSL_RV64_LIB) \
		stage1/platform.h stage1/link.ld \
		include/cxltee_runtime_handoff.h \
		stage1/include/sb_sdm_mailbox.h \
		stage1/include/sb_sdm_spdm_transport.h \
		stage1/include/sb_sdm_root_verify.h stage1/include/sb_trust_mmio.h
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -ffunction-sections \
		-fdata-sections $(STAGE1_LDFLAGS) -Istage1 -Istage1/include \
		-I$(COMMON_INC) \
		-I$(BEARSSL)/inc -I$(BAREMETAL_INC) \
		$(STAGE1_IMAGE_SOURCES) $(BEARSSL_RV64_LIB) -o $@
	./tools/check_stage1_elf.py $@ 0x80001000 0x80021000

stage1.bin: stage1.elf
	$(OBJCOPY) -O binary $< $@.unpadded
	test $$(wc -c < $@.unpadded) -le $(STAGE1_TCM_SIZE)
	cp $@.unpadded $@
	truncate -s $(STAGE1_TCM_SIZE) $@
	rm -f $@.unpadded

stage1.hex: stage1.bin
	$(OBJCOPY) -I binary -O verilog --verilog-data-width=8 \
		--reverse-bytes=8 $< $@

stage1.dump: stage1.elf
	$(OBJDUMP) -d $< > $@

$(HW_STAGE1_HEX): stage1.hex
	cp $< $@

runtime-image: runtime.elf runtime.bin runtime.dump

runtime.elf: $(RUNTIME_SOURCES) runtime/platform.h runtime/admission.h \
		runtime/gpu_profile.h runtime/device_identity.h runtime/spdm_chain.h \
		include/cxltee_runtime_handoff.h runtime/link.ld \
		stage1/include/sb_cc_platform.h stage1/include/sb_trust_mmio.h \
		$(BEARSSL_RV64_LIB) tools/check_runtime_elf.py
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -ffunction-sections \
		-fdata-sections -DCC_BAREMETAL -DGV_BAREMETAL \
		$(RUNTIME_LDFLAGS) -Iruntime -I$(COMMON_INC) \
		-Istage1/include -Icc_host/include -Igpu_verifier/include \
		-I$(BEARSSL)/inc -I$(BAREMETAL_INC) \
		$(RUNTIME_SOURCES) $(BEARSSL_RV64_LIB) -o $@
	python3 tools/check_runtime_elf.py $@

runtime.bin: runtime.elf
	$(OBJCOPY) -O binary $< $@
	test $$(wc -c < $@) -le $(RUNTIME_SIZE)

runtime.dump: runtime.elf
	$(OBJDUMP) -d $< > $@

runtime-layout-test: runtime-image
	python3 tests/test_check_runtime_elf.py

runtime/build:
	mkdir -p $@

runtime/build/test_gpu_profile: runtime/gpu_profile.c \
		runtime/test_gpu_profile.c runtime/gpu_profile.h | runtime/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Iruntime -Igpu_verifier/include \
		runtime/gpu_profile.c runtime/test_gpu_profile.c -o $@

runtime/build/test_device_identity: runtime/device_identity.c \
		runtime/test_device_identity.c runtime/device_identity.h \
		runtime/generated/cxltee_device_identity.c | runtime/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Iruntime runtime/device_identity.c runtime/test_device_identity.c \
		runtime/generated/cxltee_device_identity.c -o $@

runtime/build/test_spdm_chain: runtime/spdm_chain.c \
		runtime/test_spdm_chain.c runtime/spdm_chain.h $(BEARSSL_LIB) | runtime/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Iruntime -I$(BEARSSL)/inc runtime/spdm_chain.c \
		runtime/test_spdm_chain.c $(BEARSSL_LIB) -o $@

runtime/build/test_admission: runtime/admission.c \
		runtime/test_admission.c runtime/admission.h runtime/platform.h \
		stage1/include/sb_trust_mmio.h | runtime/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Iruntime -Istage1/include runtime/admission.c \
	runtime/test_admission.c -o $@

runtime/build/test_producer_key: runtime/producer_key.c \
		runtime/test_producer_key.c runtime/producer_key.h \
		stage1/include/sb_cc_platform.h $(RUNTIME_CC_SOURCES) \
		$(BEARSSL_LIB) | runtime/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Iruntime -Istage1/include -Icc_host/include \
		-I$(BEARSSL)/inc runtime/producer_key.c \
		runtime/test_producer_key.c $(RUNTIME_CC_SOURCES) \
		$(BEARSSL_LIB) -o $@

runtime-host-test: runtime-gpu-profile-test runtime-device-identity-test \
		runtime/build/test_gpu_profile runtime/build/test_device_identity \
		runtime/build/test_spdm_chain \
		runtime/build/test_admission runtime/build/test_producer_key
	ASAN_OPTIONS=detect_leaks=0 runtime/build/test_gpu_profile
	ASAN_OPTIONS=detect_leaks=0 runtime/build/test_device_identity
	ASAN_OPTIONS=detect_leaks=0 runtime/build/test_spdm_chain
	ASAN_OPTIONS=detect_leaks=0 runtime/build/test_admission
	ASAN_OPTIONS=detect_leaks=0 runtime/build/test_producer_key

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

stage1/build/test_sb_entropy: stage1/src/sb_entropy.c \
		stage1/test/test_sb_entropy.c stage1/include/sb_entropy.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include stage1/src/sb_entropy.c \
		stage1/test/test_sb_entropy.c -o $@

stage1/build/test_sb_sdm_rng: stage1/src/sb_sdm_rng.c \
		stage1/src/sb_sdm_mailbox.c stage1/test/test_sb_sdm_rng.c \
		stage1/include/sb_sdm_rng.h stage1/include/sb_sdm_mailbox.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include stage1/src/sb_sdm_rng.c stage1/src/sb_sdm_mailbox.c \
		stage1/test/test_sb_sdm_rng.c -o $@

stage1/build/test_sb_sdm_mailbox: stage1/src/sb_sdm_mailbox.c \
		stage1/test/test_sb_sdm_mailbox.c \
		stage1/include/sb_sdm_mailbox.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include stage1/src/sb_sdm_mailbox.c \
		stage1/test/test_sb_sdm_mailbox.c -o $@

stage1/build/test_sb_sdm_signer: stage1/src/sb_sdm_signer.c \
		stage1/test/test_sb_sdm_signer.c \
		stage1/include/sb_sdm_signer.h stage1/include/sb_sdm_mailbox.h \
		$(BEARSSL_LIB) | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include -Icc_host/include -I$(BEARSSL)/inc \
		stage1/src/sb_sdm_signer.c stage1/test/test_sb_sdm_signer.c \
		$(BEARSSL_LIB) -o $@

stage1/build/test_sb_sdm_spdm_transport: \
		stage1/src/sb_sdm_spdm_transport.c stage1/src/sb_sdm_mailbox.c \
		stage1/test/test_sb_sdm_spdm_transport.c \
		stage1/include/sb_sdm_spdm_transport.h \
		stage1/include/sb_sdm_mailbox.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include stage1/src/sb_sdm_spdm_transport.c \
		stage1/src/sb_sdm_mailbox.c \
		stage1/test/test_sb_sdm_spdm_transport.c -o $@

stage1/build/test_sb_sdm_measurements: stage1/src/sb_sdm_measurements.c \
		stage1/src/sb_sha384.c stage1/test/test_sb_sdm_measurements.c \
		stage1/include/sb_sdm_measurements.h \
		stage1/include/sb_stage1.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include stage1/src/sb_sdm_measurements.c \
		stage1/src/sb_sha384.c stage1/test/test_sb_sdm_measurements.c -o $@

stage1/build/test_sb_sdm_root_evidence: \
		stage1/src/sb_sdm_root_evidence.c stage1/src/sb_sdm_measurements.c \
		stage1/src/sb_sha384.c stage1/test/test_sb_sdm_root_evidence.c \
		stage1/include/sb_sdm_root_verify.h \
		stage1/include/sb_sdm_measurements.h \
		stage1/include/sb_trust_mmio.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include stage1/src/sb_sdm_root_evidence.c \
		stage1/src/sb_sdm_measurements.c stage1/src/sb_sha384.c \
		stage1/test/test_sb_sdm_root_evidence.c -o $@

$(BEARSSL_LIB):
	$(MAKE) -C $(BEARSSL)

$(BEARSSL_RV64_LIB):
	$(MAKE) -C cc_host build-rv64/libbearssl.a

stage1/build/test_sb_spdm_measurement_auth: \
		stage1/src/sb_spdm_measurement_auth.c stage1/src/sb_sha384.c \
		stage1/test/test_sb_spdm_measurement_auth.c \
		stage1/include/sb_spdm_measurement_auth.h \
		stage1/include/sb_stage1.h $(BEARSSL_LIB) | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include -I$(BEARSSL)/inc \
		stage1/src/sb_spdm_measurement_auth.c stage1/src/sb_sha384.c \
		stage1/test/test_sb_spdm_measurement_auth.c \
		$(BEARSSL_LIB) -o $@

stage1/build/test_sb_spdm_cert_chain: stage1/src/sb_spdm_cert_chain.c \
		stage1/src/sb_sha384.c stage1/test/test_sb_spdm_cert_chain.c \
		stage1/include/sb_spdm_cert_chain.h stage1/include/sb_stage1.h \
		$(BEARSSL_LIB) | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include -I$(BEARSSL)/inc \
		stage1/src/sb_spdm_cert_chain.c stage1/src/sb_sha384.c \
		stage1/test/test_sb_spdm_cert_chain.c $(BEARSSL_LIB) -o $@

stage1/build/test_sb_spdm_requester: stage1/src/sb_spdm_requester.c \
		stage1/src/sb_sha384.c stage1/test/test_sb_spdm_requester.c \
		stage1/include/sb_spdm_requester.h stage1/include/sb_stage1.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include stage1/src/sb_spdm_requester.c \
		stage1/src/sb_sha384.c stage1/test/test_sb_spdm_requester.c -o $@

stage1/build/test_sb_sdm_root_verify: stage1/src/sb_sdm_root_verify.c \
		stage1/test/test_sb_sdm_root_verify.c \
		stage1/include/sb_sdm_root_verify.h \
		stage1/include/sb_spdm_requester.h \
		stage1/include/sb_spdm_cert_chain.h \
		stage1/include/sb_spdm_measurement_auth.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include stage1/src/sb_sdm_root_verify.c \
		stage1/test/test_sb_sdm_root_verify.c -o $@

stage1/build/test_sb_sdm_flash: stage1/src/sb_sdm_flash.c \
		stage1/test/test_sb_sdm_flash.c stage1/include/sb_sdm_flash.h \
		stage1/include/sb_sdm_mailbox.h stage1/include/sb_stage1.h | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include stage1/src/sb_sdm_flash.c \
		stage1/test/test_sb_sdm_flash.c -o $@

stage1/build/test_sb_runtime_profile: stage1/src/sb_runtime_profile.c \
		stage1/src/sb_pmp.c stage1/test/test_sb_runtime_profile.c \
		stage1/include/sb_runtime_profile.h stage1/include/sb_pmp.h \
		stage1/include/sb_stage1.h $(BEARSSL_LIB) | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include -I$(BEARSSL)/inc \
		stage1/src/sb_runtime_profile.c stage1/src/sb_pmp.c \
		stage1/test/test_sb_runtime_profile.c $(BEARSSL_LIB) -o $@

stage1/build/test_sb_runtime_admit: stage1/src/sb_runtime_admit.c \
		stage1/src/sb_runtime_profile.c stage1/src/sb_pmp.c \
		stage1/test/test_sb_runtime_admit.c \
		stage1/include/sb_runtime_admit.h \
		stage1/include/sb_runtime_profile.h stage1/include/sb_trust_mmio.h \
		$(BEARSSL_LIB) | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror $(HOST_SANITIZERS) \
		-Istage1/include -I$(BEARSSL)/inc \
		stage1/src/sb_runtime_admit.c stage1/src/sb_runtime_profile.c \
		stage1/src/sb_pmp.c stage1/test/test_sb_runtime_admit.c \
		$(BEARSSL_LIB) -o $@

stage1-host-test: stage1/build/test_stage1_verify stage1/build/test_sb_pmp \
		stage1/build/test_sb_trust_mmio \
		stage1/build/test_sb_attestation_transport \
		stage1/build/test_sb_entropy stage1/build/test_sb_sdm_mailbox \
		stage1/build/test_sb_sdm_signer \
		stage1/build/test_sb_sdm_spdm_transport \
		stage1/build/test_sb_sdm_measurements \
		stage1/build/test_sb_sdm_root_evidence \
		stage1/build/test_sb_spdm_measurement_auth \
		stage1/build/test_sb_spdm_cert_chain \
		stage1/build/test_sb_spdm_requester \
		stage1/build/test_sb_sdm_root_verify \
		stage1/build/test_sb_sdm_flash \
		stage1/build/test_sb_runtime_profile \
		stage1/build/test_sb_runtime_admit \
		stage1/build/test_sb_sdm_rng \
		stage1/build/test_sb_cc_platform
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_stage1_verify
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_pmp
	stage1/build/test_sb_trust_mmio
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_attestation_transport
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_entropy
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_sdm_mailbox
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_sdm_signer
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_sdm_spdm_transport
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_sdm_measurements
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_sdm_root_evidence
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_spdm_measurement_auth
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_spdm_cert_chain
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_spdm_requester
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_sdm_root_verify
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_sdm_flash
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_runtime_profile
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_runtime_admit
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_sdm_rng
	ASAN_OPTIONS=detect_leaks=0 stage1/build/test_sb_cc_platform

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

stage1/build/sb_entropy.rv64.o: stage1/src/sb_entropy.c \
		stage1/include/sb_entropy.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_sdm_rng.rv64.o: stage1/src/sb_sdm_rng.c \
		stage1/include/sb_sdm_rng.h stage1/include/sb_sdm_mailbox.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_sdm_mailbox.rv64.o: stage1/src/sb_sdm_mailbox.c \
		stage1/include/sb_sdm_mailbox.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_sdm_signer.rv64.o: stage1/src/sb_sdm_signer.c \
		stage1/include/sb_sdm_signer.h stage1/include/sb_sdm_mailbox.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include \
		-Icc_host/include -I$(BAREMETAL_INC) -I$(BEARSSL)/inc -c $< -o $@

stage1/build/sb_sdm_spdm_transport.rv64.o: \
		stage1/src/sb_sdm_spdm_transport.c \
		stage1/include/sb_sdm_spdm_transport.h \
		stage1/include/sb_sdm_mailbox.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_sdm_flash.rv64.o: stage1/src/sb_sdm_flash.c \
		stage1/include/sb_sdm_flash.h stage1/include/sb_sdm_mailbox.h \
		stage1/include/sb_stage1.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_sdm_measurements.rv64.o: \
		stage1/src/sb_sdm_measurements.c \
		stage1/include/sb_sdm_measurements.h \
		stage1/include/sb_stage1.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_sdm_root_evidence.rv64.o: \
		stage1/src/sb_sdm_root_evidence.c \
		stage1/include/sb_sdm_root_verify.h \
		stage1/include/sb_sdm_measurements.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_spdm_requester.rv64.o: stage1/src/sb_spdm_requester.c \
		stage1/include/sb_spdm_requester.h \
		stage1/include/sb_stage1.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include -c $< -o $@

stage1/build/sb_spdm_cert_chain.rv64.o: stage1/src/sb_spdm_cert_chain.c \
		stage1/include/sb_spdm_cert_chain.h \
		stage1/include/sb_stage1.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include \
		-I$(BAREMETAL_INC) -I$(BEARSSL)/inc -c $< -o $@

stage1/build/sb_spdm_measurement_auth.rv64.o: \
		stage1/src/sb_spdm_measurement_auth.c \
		stage1/include/sb_spdm_measurement_auth.h \
		stage1/include/sb_stage1.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include \
		-I$(BAREMETAL_INC) -I$(BEARSSL)/inc -c $< -o $@

stage1/build/sb_sdm_root_verify.rv64.o: stage1/src/sb_sdm_root_verify.c \
		stage1/include/sb_sdm_root_verify.h \
		stage1/include/sb_spdm_requester.h \
		stage1/include/sb_spdm_cert_chain.h \
		stage1/include/sb_spdm_measurement_auth.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include \
		-I$(BEARSSL)/inc -c $< -o $@

stage1/build/sb_runtime_profile.rv64.o: stage1/src/sb_runtime_profile.c \
		stage1/include/sb_runtime_profile.h stage1/include/sb_pmp.h \
		stage1/include/sb_stage1.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include \
		-I$(BAREMETAL_INC) -I$(BEARSSL)/inc -c $< -o $@

stage1/build/sb_runtime_admit.rv64.o: stage1/src/sb_runtime_admit.c \
		stage1/include/sb_runtime_admit.h \
		stage1/include/sb_runtime_profile.h stage1/include/sb_trust_mmio.h \
		stage1/include/sb_pmp.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) -Istage1/include \
		-I$(BEARSSL)/inc -c $< -o $@

stage1/build/test_sb_cc_platform: stage1/src/sb_cc_platform.c \
		stage1/src/sb_attestation_transport.c stage1/src/sb_entropy.c \
		stage1/src/sb_sdm_rng.c stage1/src/sb_sdm_mailbox.c \
		stage1/src/sb_sdm_signer.c \
		stage1/test/test_sb_cc_platform.c stage1/include/sb_cc_platform.h \
		stage1/include/sb_sdm_rng.h stage1/include/sb_sdm_signer.h \
		stage1/include/sb_trust_mmio.h $(BEARSSL_LIB) | stage1/build
	$(HOST_CC) -std=c11 -Wall -Wextra -Werror \
		-fsanitize=address,undefined -fno-omit-frame-pointer \
		-Istage1/include -Icc_host/include -I$(BEARSSL)/inc \
		stage1/src/sb_cc_platform.c stage1/src/sb_attestation_transport.c \
		stage1/src/sb_entropy.c stage1/src/sb_sdm_rng.c \
		stage1/src/sb_sdm_mailbox.c stage1/src/sb_sdm_signer.c \
		stage1/test/test_sb_cc_platform.c $(BEARSSL_LIB) -o $@

stage1/build/sb_cc_platform.rv64.o: stage1/src/sb_cc_platform.c \
		stage1/include/sb_cc_platform.h stage1/include/sb_sdm_rng.h \
		stage1/include/sb_trust_mmio.h | stage1/build
	$(CC) $(ARCH_FLAGS) $(FREESTANDING_FLAGS) \
		-Istage1/include -Icc_host/include -c $< -o $@

stage1-rv64-check: stage1/build/sb_sha384.rv64.o \
		stage1/build/sb_stage1.rv64.o stage1/build/sb_pmp.rv64.o \
		stage1/build/sb_pmp_riscv.rv64.o \
		stage1/build/sb_attestation_transport.rv64.o \
		stage1/build/sb_entropy.rv64.o stage1/build/sb_sdm_mailbox.rv64.o \
		stage1/build/sb_sdm_signer.rv64.o \
		stage1/build/sb_sdm_spdm_transport.rv64.o \
		stage1/build/sb_sdm_flash.rv64.o \
		stage1/build/sb_sdm_measurements.rv64.o \
		stage1/build/sb_sdm_root_evidence.rv64.o \
		stage1/build/sb_spdm_requester.rv64.o \
		stage1/build/sb_spdm_cert_chain.rv64.o \
		stage1/build/sb_spdm_measurement_auth.rv64.o \
		stage1/build/sb_sdm_root_verify.rv64.o \
		stage1/build/sb_runtime_profile.rv64.o \
		stage1/build/sb_runtime_admit.rv64.o \
		stage1/build/sb_sdm_rng.rv64.o \
		stage1/build/sb_cc_platform.rv64.o

stage1-pmp-backend-test:
	bash stage1/test/test_pmp_rv64_backend.sh

test-stage1: stage1-image stage1-host-test stage1-rv64-check \
	stage1-pmp-backend-test stage1-profile-test stage1-runtime-profile-test

test-stage1: stage1-runtime-image-test runtime-layout-test

clean:
	rm -f stage0.elf stage0.bin stage0.bin.unpadded stage0.hex stage0.dump
	rm -f stage1.elf stage1.bin stage1.bin.unpadded stage1.hex stage1.dump
	rm -f runtime.elf runtime.bin runtime.dump
	rm -rf stage1/build
