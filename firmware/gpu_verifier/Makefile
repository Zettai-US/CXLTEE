# GPU attestation verifier — dual-target build.
#
#   test        : host KAT of the parser (Hopper+Blackwell), ASan/UBSan
#   test-crypto : host KAT of the signature stage (BearSSL ECDSA-P384/SHA-384)
#   fuzz        : libFuzzer on the parser (needs a real clang, e.g. clang-19)
#   rv64        : bare-metal rv64imac object build of the parser core
#
# Same portable core (src/*.c) feeds all targets; only harness/toolchain differ.

CC_HOST  ?= cc
CC_RV64  ?= riscv64-linux-gnu-gcc
CLANG    ?= clang-19                 # default `clang` on this box is a broken ClangIR fork

# BearSSL: crypto backend (ECDSA-P384/SHA-384/X.509), in-project submodule.
#   git submodule update --init   # then it builds automatically below
BEARSSL      ?= third_party/BearSSL
BEARSSL_INC  := -I$(BEARSSL)/inc
BEARSSL_LIB  := $(BEARSSL)/build/libbearssl.a

INC      := -Iinclude
CORE     := src/gv_reader.c src/gv_report.c src/gv_settings.c src/gv_status.c src/gv_opaque.c src/gv_rim.c
CRYPTO   := src/gv_crypto.c src/gv_x509.c src/gv_verify.c

HOST_CFLAGS := $(INC) -std=c11 -O1 -g -Wall -Wextra -Werror \
               -fsanitize=address,undefined -fno-omit-frame-pointer
RV64_CFLAGS := $(INC) -std=c11 -O2 -Wall -Wextra -Werror \
               -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany \
               -nostdlib -ffreestanding -DGV_BAREMETAL

FIXTURE := test/fixtures/hopperAttestationReport.hex

.PHONY: all test test-crypto test-rim test-verify fuzz rv64 clean
all: test test-rim test-crypto test-verify

kat_report: $(CORE) test/kat_report.c
	$(CC_HOST) $(HOST_CFLAGS) $^ -o $@
test: kat_report
	./kat_report

kat_rim: $(CORE) test/kat_rim.c
	$(CC_HOST) $(HOST_CFLAGS) $^ -o $@
test-rim: kat_rim
	./kat_rim

# Build the in-project BearSSL static lib on demand (after submodule init).
$(BEARSSL_LIB):
	@test -f $(BEARSSL)/Makefile || { echo "run: git submodule update --init $(BEARSSL)"; exit 1; }
	$(MAKE) -C $(BEARSSL) lib CC=$(CC_HOST)

kat_crypto: $(CORE) $(CRYPTO) test/kat_crypto.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) $(CORE) $(CRYPTO) test/kat_crypto.c $(BEARSSL_LIB) -o $@
test-crypto: kat_crypto
	./kat_crypto

kat_verify: $(CORE) $(CRYPTO) test/kat_verify.c $(BEARSSL_LIB)
	$(CC_HOST) $(HOST_CFLAGS) $(BEARSSL_INC) $(CORE) $(CRYPTO) test/kat_verify.c $(BEARSSL_LIB) -o $@
test-verify: kat_verify
	./kat_verify

fuzz_report: $(CORE) fuzz/fuzz_report.c
	$(CLANG) $(INC) -std=c11 -O1 -g -fsanitize=address,undefined,fuzzer $^ -o $@
fuzz: fuzz_report
	mkdir -p corpus && cp -n $(FIXTURE) corpus/ 2>/dev/null || true
	./fuzz_report -max_len=8192 -runs=200000 corpus/

# Parser core compiles freestanding for RV64 today. Crypto (BearSSL) rv64
# cross-build + memcpy/memset shim is WS-4 (on-chip deployment).
rv64:
	$(CC_RV64) $(RV64_CFLAGS) -c $(CORE)
	@echo "OK: parser core compiles freestanding for rv64imac (no libc)"

clean:
	rm -f kat_report kat_crypto fuzz_report *.o
