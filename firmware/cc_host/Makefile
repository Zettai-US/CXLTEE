# CC-session engine (WS-6a) — dual-target build, same discipline as gpu_verifier.
#
#   test-kdf   : host KAT of the CC key schedule (HKDF-Expand + ratchet + labels)
#   test-ccsl  : host KAT of the secured-message layer (AES-256-GCM + IV rules)
#   test-spdm-kdf : host KAT of the SPDM session key schedule (-> exportMasterKey)
#   test-spdm-record : host KAT of SPDM secured-message records (replay/reorder)
#   test-handshake : host KAT of the SPDM requester (loopback responder + faults)
#   test-session : INTEGRATION — session -> records -> GET_MEASUREMENTS -> gv_verify
#                  on the real captured Blackwell attestation report
#   fuzz       : libFuzzer on the untrusted-input surface (handshake + records)
#   rv64       : bare-metal rv64imac object build (freestanding, no libc)
#   rv64-size  : cross-build BearSSL + link the real stack, report Rocket footprint
#   rv64-stack : worst-case stack frame per function (no heap: stack is the budget)
#   vectors    : regenerate test/cc_vectors.h (needs python3 + cryptography)
#
# Vectors (test/cc_vectors.h) are generated independently by test/genvec.py
# (Python hmac/hashlib + cryptography), which reproduces the published RFC 5869
# OKMs — so a passing KAT is cross-implementation evidence.

CC_HOST  ?= cc
CLANG    ?= clang-19               # default `clang` here is a broken ClangIR fork
CC_RV64  ?= riscv64-linux-gnu-gcc
AR_RV64  ?= riscv64-linux-gnu-ar
LD_RV64  ?= riscv64-linux-gnu-ld
SIZE_RV64 ?= riscv64-linux-gnu-size

# BearSSL: shared with the verifier (one in-project submodule, not a second copy).
#   git submodule update --init firmware/gpu_verifier/third_party/BearSSL
BEARSSL      ?= ../gpu_verifier/third_party/BearSSL
BEARSSL_INC  := -I$(BEARSSL)/inc
BEARSSL_LIB  := $(BEARSSL)/build/libbearssl.a

# Freestanding libc shims (shared with gpu_verifier) — bare-metal builds only.
BAREMETAL ?= ../baremetal
BM_INC    := -I$(BAREMETAL)/include
BM_SRC    := $(BAREMETAL)/src/bm_string.c

INC      := -Iinclude
CORE     := src/cc_status.c src/cc_hkdf.c src/cc_aead.c src/cc_kdf.c src/cc_rm_kdf.c src/cc_ccsl.c src/cc_spdm_kdf.c src/cc_spdm_record.c src/cc_attest.c src/cc_spdm_transcript.c src/cc_spdm_msg.c src/cc_ecdhe.c src/cc_session.c src/cc_session_rm.c src/cc_responder.c src/cc_gsp_rpc.c src/cc_gsp_msgq.c src/cc_channel_binding.c src/cc_nv_spdm_transport.c

CORE += src/cc_ingress.c

HOST_CFLAGS := $(INC) -std=c11 -O1 -g -Wall -Wextra -Werror \
               -fsanitize=address,undefined -fno-omit-frame-pointer
RV64_CFLAGS := $(INC) -std=c11 -O2 -Wall -Wextra -Werror \
               -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany \
               -nostdlib -ffreestanding -DCC_BAREMETAL

.PHONY: all test-fabric-kdf interop fuzz test-dsm test-gsp-rpc test-msgq test-msgq fuzz-record fuzz-handshake test-kdf test-ccsl test-spdm-kdf test-spdm-record test-handshake test-session rv64 rv64-size rv64-stack vectors clean
all: test-kdf test-rm-session test-rm-kdf test-ccsl test-spdm-kdf test-spdm-record test-handshake test-session test-dsm test-gsp-rpc test-msgq test-fabric-kdf test-firmware-keys test-td-binding test-transport

.PHONY: test-ingress
all: test-ingress
kat_ingress: $(CORE) $(wildcard include/*.h) test/kat_ingress.c test/td_spdm_fixture.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/td_spdm_fixture.c test/kat_ingress.c $(BEARSSL_LIB) -o $@
test-ingress: kat_ingress
	mkdir -p build-ingress
	./kat_ingress build-ingress/synthetic-vector.bin
	python3 test/check_ingress.py build-ingress/synthetic-vector.bin

.PHONY: test-transport
.PHONY: test-maintenance
all: test-maintenance
kat_maintenance: $(CORE) $(wildcard include/*.h) test/kat_maintenance.c test/plat_loopback.c test/plat_loopback.h $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_maintenance.c test/plat_loopback.c $(BEARSSL_LIB) -o $@
test-maintenance: kat_maintenance
	mkdir -p build-maintenance
	./kat_maintenance build-maintenance/fixture-records.jsonl
	python3 test/check_maintenance.py build-maintenance/fixture-records.jsonl

kat_transport: $(CORE) $(wildcard include/*.h) test/kat_transport.c test/plat_loopback.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_transport.c test/plat_loopback.c $(BEARSSL_LIB) -o $@
test-transport: kat_transport
	./kat_transport
	CC_HOST='$(CC_HOST)' python3 test/check_nv_transport.py

kat_kdf kat_rm_kdf kat_ccsl kat_spdm_kdf kat_spdm_record kat_handshake \
kat_session kat_dsm kat_gsp_rpc kat_msgq kat_fabric_kdf kat_firmware_keys: $(wildcard include/*.h)

.PHONY: test-rm-kdf
kat_rm_session: $(CORE) test/kat_rm_session.c test/plat_loopback.c $(wildcard include/*.h) $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_rm_session.c test/plat_loopback.c $(BEARSSL_LIB) -o $@
.PHONY: test-rm-session
test-rm-session: kat_rm_session
	./kat_rm_session

kat_rm_kdf: $(CORE) test/kat_rm_kdf.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_rm_kdf.c $(BEARSSL_LIB) -o $@
test-rm-kdf: kat_rm_kdf
	./kat_rm_kdf
	CC_HOST='$(CC_HOST)' python3 test/check_rm_kdf.py

.PHONY: test-firmware-keys
kat_firmware_keys: $(CORE) test/kat_firmware_keys.c test/plat_loopback.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_firmware_keys.c test/plat_loopback.c $(BEARSSL_LIB) -o $@
test-firmware-keys: kat_firmware_keys
	./kat_firmware_keys

$(BEARSSL_LIB):
	@test -f $(BEARSSL)/Makefile || { echo "run: git submodule update --init $(BEARSSL)"; exit 1; }
	$(MAKE) -C $(BEARSSL) lib CC=$(CC_HOST)

kat_kdf: $(CORE) test/kat_kdf.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_kdf.c $(BEARSSL_LIB) -o $@
test-kdf: kat_kdf
	./kat_kdf

kat_ccsl: $(CORE) test/kat_ccsl.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_ccsl.c $(BEARSSL_LIB) -o $@
test-ccsl: kat_ccsl
	./kat_ccsl

kat_spdm_kdf: $(CORE) test/kat_spdm_kdf.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_spdm_kdf.c $(BEARSSL_LIB) -o $@
test-spdm-kdf: kat_spdm_kdf
	./kat_spdm_kdf

kat_spdm_record: $(CORE) test/kat_spdm_record.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_spdm_record.c $(BEARSSL_LIB) -o $@
test-spdm-record: kat_spdm_record
	./kat_spdm_record

kat_handshake: $(CORE) test/kat_handshake.c test/plat_loopback.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_handshake.c \
	    test/plat_loopback.c $(BEARSSL_LIB) -o $@
test-handshake: kat_handshake
	./kat_handshake

kat_dsm: $(CORE) test/kat_dsm.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_dsm.c $(BEARSSL_LIB) -o $@
test-dsm: kat_dsm
	./kat_dsm

.PHONY: test-td-binding
kat_td_binding: $(CORE) $(wildcard include/*.h) test/kat_td_binding.c test/td_spdm_fixture.c test/td_spdm_fixture.h $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/td_spdm_fixture.c test/kat_td_binding.c $(BEARSSL_LIB) -o $@
test-td-binding: kat_td_binding
	./kat_td_binding

kat_gsp_rpc: $(CORE) test/kat_gsp_rpc.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_gsp_rpc.c $(BEARSSL_LIB) -o $@
test-gsp-rpc: kat_gsp_rpc
	./kat_gsp_rpc

kat_msgq: $(CORE) test/kat_msgq.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -Itest $(CORE) test/kat_msgq.c $(BEARSSL_LIB) -o $@
test-msgq: kat_msgq
	./kat_msgq

# Hardened key custody: proves the fabric ratchet derives byte-identical keys to
# the software one. A divergence here would break GPU interop silently.
# Built WITH the bring-up escape hatch on purpose: it is the one place both
# custody models exist at once, which is what lets it prove they agree. Every
# other suite builds hardened, i.e. exactly as production must ship.
kat_fabric_kdf: $(CORE) test/kat_fabric_kdf.c test/plat_loopback.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) -DCC_ALLOW_SOFTWARE_RATCHET $(BEARSSL_INC) -Itest $(CORE) test/kat_fabric_kdf.c test/plat_loopback.c $(BEARSSL_LIB) -o $@
test-fabric-kdf: kat_fabric_kdf
	./kat_fabric_kdf

# Integration: the full path on the real Blackwell report. Links the verifier
# (WS-1) alongside the session engine, which is the point — this is the join.
GV_SRC := $(wildcard ../gpu_verifier/src/*.c)
kat_session: $(CORE) $(GV_SRC) test/kat_session.c test/plat_loopback.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) -I../gpu_verifier/include -Itest \
	    $(CORE) $(GV_SRC) test/kat_session.c test/plat_loopback.c $(BEARSSL_LIB) -o $@
test-session: kat_session
	./kat_session

# The engine core compiles freestanding for RV64 today. BearSSL's headers pull
# <string.h>, which a freestanding target does not have — firmware/baremetal
# supplies it (declarations + definitions), so BM_INC must come first.
# Cross-building the BearSSL library itself is the rest of WS-4.
rv64:
	$(CC_RV64) $(RV64_CFLAGS) $(BM_INC) $(BEARSSL_INC) -c $(CORE) $(BM_SRC)
	@echo "OK: CC engine core + baremetal shims compile freestanding for rv64imac (no libc)"

# --- fuzzing the untrusted-input surface -------------------------------------
# Every SPDM response is attacker-controlled until FINISH verifies, and the
# secured-record decoder parses peer-supplied lengths on every message. Both get
# libFuzzer + ASan/UBSan. CLANG must be a real clang (the default on this box is
# a broken ClangIR fork), hence clang-19.
FUZZ_CFLAGS := $(INC) -std=c11 -O1 -g -fsanitize=address,undefined,fuzzer

fuzz_handshake: $(CORE) fuzz/fuzz_handshake.c
	$(CLANG) $(FUZZ_CFLAGS) $(BEARSSL_INC) $(CORE) fuzz/fuzz_handshake.c \
	    $(BEARSSL_LIB) -o $@
fuzz_record: $(CORE) fuzz/fuzz_record.c
	$(CLANG) $(FUZZ_CFLAGS) $(BEARSSL_INC) $(CORE) fuzz/fuzz_record.c \
	    $(BEARSSL_LIB) -o $@

# Seed the corpus with a real successful handshake: random bytes cannot build a
# valid ALGORITHMS response, so without this the fuzzer never reaches
# KEY_EXCHANGE_RSP / FINISH_RSP parsing.
mkseed: $(CORE) fuzz/mkseed.c test/plat_loopback.c $(BEARSSL_LIB)
	$(CC_HOST) $(INC) -std=c11 -O1 -g $(BEARSSL_INC) -Itest \
	    $(CORE) fuzz/mkseed.c test/plat_loopback.c $(BEARSSL_LIB) -o $@

FUZZ_RUNS ?= 200000
fuzz-handshake: fuzz_handshake mkseed
	mkdir -p corpus/handshake
	./mkseed corpus/handshake/valid_handshake.bin
	./fuzz_handshake -max_len=4096 -runs=$(FUZZ_RUNS) corpus/handshake
fuzz-record: fuzz_record mkseed
	mkdir -p corpus/record corpus/handshake
	./mkseed corpus/handshake/valid_handshake.bin corpus/record/valid_record.bin
	./fuzz_record -max_len=4096 -runs=$(FUZZ_RUNS) corpus/record
fuzz: fuzz-record fuzz-handshake

# --- interop against the DMTF reference responder ----------------------------
# libspdm is a TEST ORACLE, built out of tree; nothing in firmware/ depends on
# it. Build it first (see specs/2026-08-06-libspdm-interop.md), then:
#   make interop LIBSPDM=/path/to/libspdm
# Run from libspdm's unit_test/sample_key directory so its sample certs resolve.
LIBSPDM ?= /path/to/libspdm
LIBSPDM_LIBS := -lspdm_responder_lib -lspdm_common_lib -lspdm_crypt_lib \
                -lspdm_crypt_ext_lib -lspdm_secured_message_lib \
                -lspdm_device_secret_lib_sample -lcryptlib_mbedtls \
                -lmbedcrypto -lmbedtls -lmbedx509 -lmemlib -ldebuglib \
                -lmalloclib -lplatform_lib -lrnglib

interop_libspdm: $(CORE) interop/interop_libspdm.c $(BEARSSL_LIB)
	@test -d $(LIBSPDM)/build/lib || { echo "set LIBSPDM=<path to a built libspdm>"; exit 1; }
	$(CC_HOST) $(INC) -std=c11 -O1 -g -Wall $(BEARSSL_INC) \
	    -I$(LIBSPDM)/include -I$(LIBSPDM)/os_stub/include \
	    $(CORE) interop/interop_libspdm.c $(BEARSSL_LIB) \
	    -Wl,--start-group -L$(LIBSPDM)/build/lib $(LIBSPDM_LIBS) -Wl,--end-group -o $@

interop: interop_libspdm
	cd $(LIBSPDM)/unit_test/sample_key && $(CURDIR)/interop_libspdm

# --- WS-4: the whole stack, cross-built and measured for the Rocket ----------
#
# BearSSL cross-builds freestanding once three hosted dependencies are cut:
#   BR_USE_*_RAND / BR_RDRAND  — OS entropy (ours is a separately validated
#                                platform entropy provider)
#   BR_USE_UNIX_TIME/WIN32     — the default clock; with both off, x509_minimal
#                                fails closed (BR_ERR_X509_TIME_UNKNOWN) and we
#                                always pass validation time explicitly anyway
# plus firmware/baremetal's <string.h>/<limits.h> (a freestanding target has
# neither, and this toolchain ships only the lp64d glibc multilib).
RV64_BSFLAGS := -W -Wall -Os -std=c99 -march=rv64imac_zicsr -mabi=lp64 \
                -mcmodel=medany -ffreestanding -nostdlib -I$(CURDIR)/$(BAREMETAL)/include \
                -DBR_USE_GETENTROPY=0 -DBR_USE_URANDOM=0 -DBR_USE_WIN32_RAND=0 \
                -DBR_RDRAND=0 -DBR_USE_UNIX_TIME=0 -DBR_USE_WIN32_TIME=0
RV64_BSDIR   := build-rv64

$(RV64_BSDIR)/libbearssl.a:
	$(MAKE) -C $(BEARSSL) lib CC=$(CC_RV64) BUILD=$(CURDIR)/$(RV64_BSDIR) \
	    CFLAGS="$(RV64_BSFLAGS)" AR=$(AR_RV64) LD=$(LD_RV64)

# Link the real entry points (verifier + CC engine + BearSSL) and report the
# footprint against the Rocket code-RAM budget.
rv64-size: $(RV64_BSDIR)/libbearssl.a
	$(CC_RV64) -std=c11 -Os -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany \
	    -ffreestanding -nostdlib -ffunction-sections -fdata-sections \
	    $(BM_INC) -I../gpu_verifier/include $(INC) $(BEARSSL_INC) \
	    test/size_probe.c ../gpu_verifier/src/*.c $(CORE) $(BM_SRC) \
	    $(RV64_BSDIR)/libbearssl.a -Wl,--gc-sections -Wl,-e,_start -o $(RV64_BSDIR)/probe.elf
	@echo "--- Rocket footprint (target: <= 128 KB code RAM) ---"
	@$(SIZE_RV64) $(RV64_BSDIR)/probe.elf

# Worst-case stack per function (there is no heap, so the stack is the whole
# dynamic budget). Peak usage is the deepest call chain, not the largest single
# frame — gv_verify -> gv_x509_verify_chain dominates today.
rv64-stack:
	@mkdir -p $(RV64_BSDIR)/su
	@cd $(RV64_BSDIR)/su && for f in $(CURDIR)/src/*.c $(CURDIR)/../gpu_verifier/src/*.c; do \
	    $(CC_RV64) -std=c11 -Os -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany \
	      -ffreestanding -nostdlib -fstack-usage \
	      -I$(CURDIR)/$(BAREMETAL)/include -I$(CURDIR)/include \
	      -I$(CURDIR)/../gpu_verifier/include -I$(CURDIR)/$(BEARSSL)/inc \
	      -c "$$f" -o "$$(basename $$f).o" 2>/dev/null; done
	@echo "--- largest stack frames (bytes) ---"
	@cat $(RV64_BSDIR)/su/*.su | awk -F'\t' '{split($$1,a,":"); printf "%6d  %s\n", $$2, a[4]}' \
	    | sort -rn | head -8

# Regenerate test vectors (needs python3 + `cryptography`); only when the
# contract changes — the checked-in header is the reviewed artefact.
vectors:
	python3 test/genvec.py > test/cc_vectors.h

clean:
	rm -f kat_rm_kdf kat_rm_session kat_td_binding kat_transport kat_ingress kat_maintenance
	rm -f interop_libspdm mkseed kat_msgq kat_gsp_rpc kat_dsm kat_kdf kat_ccsl kat_spdm_kdf kat_spdm_record kat_handshake kat_session fuzz_handshake fuzz_record *.o
	rm -rf $(RV64_BSDIR)

# GSP host-courier bring-up probe (WS-6a M2a): talks to the real GPU over
# BAR0; read-only 'probe' is safe with the NVIDIA driver loaded.
gsp-probe: tools/gsp_hb.c
	$(CC_HOST) -std=c11 -O1 -g -Wall -Wextra -Werror tools/gsp_hb.c -o $@

.PHONY: gsp-probe
