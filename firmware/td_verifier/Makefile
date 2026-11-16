CC_HOST ?= cc
CC_RV64 ?= riscv64-linux-gnu-gcc
CLANG ?= clang-19
RV64_ENROLL_OUTPUT ?= build-rv64-enroll
BEARSSL ?= ../gpu_verifier/third_party/BearSSL
BEARSSL_LIB := $(BEARSSL)/build/libbearssl.a
CORE := src/td_quote.c src/td_quote_crypto.c
X509 := src/td_der.c src/td_cert.c src/td_pck_extension.c src/td_crl.c src/td_x509.c src/td_intel_root.c
COLLATERAL := src/td_json.c src/td_collateral.c
PROOF := src/td_pem.c src/td_proof.c
ADMISSION := src/td_admission.c
CONTROL := src/td_control.c
ENROLL := src/td_enroll.c
RELAY := src/td_gpu_relay.c
RELAY += src/td_gpu_maintenance.c src/td_gpu_bootstrap.c
RM := src/td_rm_service.c
CC_ENGINE := $(wildcard ../cc_host/src/*.c)
HEADERS := $(wildcard include/*.h)
INC := -Iinclude -I../cc_host/include -I$(BEARSSL)/inc
WARN := -std=c11 -Wall -Wextra -Werror
HOST_FLAGS := $(WARN) -O1 -g -fsanitize=address,undefined -fno-omit-frame-pointer

.PHONY: all test test-x509 test-collateral test-pem test-proof test-admission test-control test-enrollment test-gpu-relay test-rv64-enrollment rv64 fuzz fuzz-x509 fuzz-json fuzz-pem clean
all: test

.PHONY: test-fpga-client
test-fpga-client: $(BEARSSL_LIB)
	CC_HOST='$(CC_HOST)' python3 test/check_fpga_client.py --sanitize

.PHONY: test-lab-bootstrap
test-lab-bootstrap: $(BEARSSL_LIB)
	CC_HOST='$(CC_HOST)' python3 test/check_fpga_client.py --sanitize --bootstrap

.PHONY: test-native-flow
.PHONY: test-gpu-maintenance
test-gpu-maintenance: $(BEARSSL_LIB)
	python3 ../tests/check_gpu_maintenance.py --output build-maintenance --sanitize

test-native-flow:
	mkdir -p build-native-flow
	$(CC_HOST) $(INC) $(HOST_FLAGS) src/td_native_flow.c test/kat_native_flow.c -o build-native-flow/test
	./build-native-flow/test

$(BEARSSL_LIB):
	$(MAKE) -C $(BEARSSL) lib CC=$(CC_HOST)

kat_quote: $(CORE) $(HEADERS) test/kat_quote.c $(BEARSSL_LIB)
	$(CC_HOST) $(INC) $(HOST_FLAGS) $(CORE) test/kat_quote.c $(BEARSSL_LIB) -o $@

kat_x509: $(X509) $(HEADERS) $(wildcard src/*.h) test/kat_x509.c test/td_x509_test.h $(BEARSSL_LIB)
	$(CC_HOST) $(INC) -Itest $(HOST_FLAGS) -DTD_X509_TEST_ROOT $(X509) test/kat_x509.c $(BEARSSL_LIB) -o $@

test-x509: kat_x509
	./kat_x509
	CC_HOST='$(CC_HOST)' python3 test/check_x509.py

kat_collateral: $(CORE) $(X509) $(COLLATERAL) $(HEADERS) $(wildcard src/*.h) test/kat_collateral.c test/collateral_modeled_claims.h $(BEARSSL_LIB)
	$(CC_HOST) $(INC) -Itest $(HOST_FLAGS) $(CORE) $(X509) $(COLLATERAL) test/kat_collateral.c $(BEARSSL_LIB) -o $@

test-collateral: kat_collateral
	./kat_collateral
	CC_HOST='$(CC_HOST)' python3 test/check_collateral.py

kat_pem: src/td_pem.c src/td_pem.h $(HEADERS) test/kat_pem.c
	$(CC_HOST) $(INC) -Isrc $(HOST_FLAGS) src/td_pem.c test/kat_pem.c -o $@

test-pem: kat_pem
	./kat_pem

test-proof: test-pem $(BEARSSL_LIB)
	CC_HOST='$(CC_HOST)' python3 test/check_proof.py

kat_admission: $(CORE) $(X509) $(COLLATERAL) $(PROOF) $(ADMISSION) $(HEADERS) $(wildcard src/*.h) test/kat_admission.c $(BEARSSL_LIB)
	$(CC_HOST) $(INC) $(HOST_FLAGS) $(CORE) $(X509) $(COLLATERAL) $(PROOF) $(ADMISSION) test/kat_admission.c $(BEARSSL_LIB) -o $@

test-admission: kat_admission
	./kat_admission
	CC_HOST='$(CC_HOST)' python3 test/check_admission.py --sanitize

kat_td_control: $(CORE) $(X509) $(COLLATERAL) $(PROOF) $(ADMISSION) $(CONTROL) $(CC_ENGINE) $(HEADERS) $(wildcard src/*.h) $(wildcard ../cc_host/include/*.h) test/kat_td_control.c ../cc_host/test/td_spdm_fixture.c ../cc_host/test/td_spdm_fixture.h $(BEARSSL_LIB)
	$(CC_HOST) $(INC) -I../cc_host/test $(HOST_FLAGS) $(CORE) $(X509) $(COLLATERAL) $(PROOF) $(ADMISSION) $(CONTROL) $(CC_ENGINE) ../cc_host/test/td_spdm_fixture.c test/kat_td_control.c $(BEARSSL_LIB) -o $@

test-control: kat_td_control
	./kat_td_control
	CC_HOST='$(CC_HOST)' python3 test/check_control.py --sanitize

kat_enroll: $(CORE) $(X509) $(COLLATERAL) $(PROOF) $(ADMISSION) $(CONTROL) $(ENROLL) $(CC_ENGINE) $(HEADERS) $(wildcard src/*.h) $(wildcard ../cc_host/include/*.h) test/kat_enroll.c ../cc_host/test/td_spdm_fixture.c ../cc_host/test/td_spdm_fixture.h $(BEARSSL_LIB)
	$(CC_HOST) $(INC) -I../cc_host/test $(HOST_FLAGS) $(CORE) $(X509) $(COLLATERAL) $(PROOF) $(ADMISSION) $(CONTROL) $(ENROLL) $(CC_ENGINE) ../cc_host/test/td_spdm_fixture.c test/kat_enroll.c $(BEARSSL_LIB) -o $@

test-enrollment: kat_enroll
	./kat_enroll
	CC_HOST='$(CC_HOST)' python3 test/check_enroll.py --sanitize

# Explicit laboratory trust tests; never enable the profile in ordinary builds.
.PHONY: test-lab-admission
LAB_TEST_OUTPUT ?= build-lab-admission
test-lab-admission: $(BEARSSL_LIB) ../cc_host/build-rv64/libbearssl.a
	python3 test/check_lab_admission.py --output '$(LAB_TEST_OUTPUT)'

.PHONY: test-lab-client
LAB_CLIENT_OUTPUT ?= build-lab-client
test-lab-client: $(BEARSSL_LIB)
	python3 test/check_lab_client.py --output '$(LAB_CLIENT_OUTPUT)'

kat_handoff: $(CORE) $(X509) $(COLLATERAL) $(PROOF) $(ADMISSION) $(CONTROL) $(ENROLL) $(CC_ENGINE) $(HEADERS) $(wildcard src/*.h) test/kat_handoff.c $(BEARSSL_LIB)
	$(CC_HOST) $(INC) $(HOST_FLAGS) $(CORE) $(X509) $(COLLATERAL) $(PROOF) $(ADMISSION) $(CONTROL) $(ENROLL) $(CC_ENGINE) test/kat_handoff.c $(BEARSSL_LIB) -o $@

test-gpu-relay: kat_handoff
	./kat_handoff
	python3 test/check_gpu_relay.py --sanitize

../cc_host/build-rv64/libbearssl.a:
	$(MAKE) -C ../cc_host build-rv64/libbearssl.a

test-rv64-enrollment: $(BEARSSL_LIB) ../cc_host/build-rv64/libbearssl.a
	python3 test/check_rv64_enroll.py --output '$(RV64_ENROLL_OUTPUT)'

test: kat_quote test-x509 test-collateral test-proof test-admission test-control test-enrollment test-gpu-relay
	./kat_quote
	CC_HOST='$(CC_HOST)' python3 test/check_quote.py

rv64:
	mkdir -p build-rv64
	$(CC_RV64) $(INC) -I../baremetal/include $(WARN) -O2 -ffreestanding -nostdlib -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany -fstack-usage -c src/td_quote.c -o build-rv64/td_quote.o
	$(CC_RV64) $(INC) -I../baremetal/include $(WARN) -O2 -ffreestanding -nostdlib -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany -fstack-usage -c src/td_quote_crypto.c -o build-rv64/td_quote_crypto.o
	@for file in $(X509) $(COLLATERAL) $(PROOF) $(ADMISSION) $(CONTROL) $(ENROLL) $(RELAY) $(RM); do $(CC_RV64) $(INC) -I../baremetal/include $(WARN) -O2 -ffreestanding -nostdlib -march=rv64imac_zicsr -mabi=lp64 -mcmodel=medany -fstack-usage -c $$file -o build-rv64/$$(basename $$file .c).o || exit 1; done
	riscv64-linux-gnu-nm build-rv64/td_x509.o > build-rv64/td_x509.symbols
	@if rg td_x509_test_ build-rv64/td_x509.symbols; then echo 'ERROR: test root API in normal object'; exit 1; fi
	riscv64-linux-gnu-nm build-rv64/td_collateral.o > build-rv64/td_collateral.symbols
	@if rg td_collateral_test_ build-rv64/td_collateral.symbols; then echo 'ERROR: test signer API in normal object'; exit 1; fi
	riscv64-linux-gnu-nm build-rv64/td_proof.o > build-rv64/td_proof.symbols
	@if rg 'td_proof_test_|td_x509_test_|td_collateral_test_' build-rv64/td_proof.symbols; then echo 'ERROR: test trust API in normal proof object'; exit 1; fi
	riscv64-linux-gnu-nm build-rv64/td_admission.o > build-rv64/td_admission.symbols
	@if rg 'td_admission_test_|td_proof_test_|td_x509_test_|td_collateral_test_' build-rv64/td_admission.symbols; then echo 'ERROR: test trust API in normal admission object'; exit 1; fi
	riscv64-linux-gnu-nm build-rv64/td_control.o > build-rv64/td_control.symbols
	@if rg 'td_control_test_|td_admission_test_|td_proof_test_|td_x509_test_|td_collateral_test_|td_test_' build-rv64/td_control.symbols; then echo 'ERROR: test trust API in normal control object'; exit 1; fi
	riscv64-linux-gnu-nm build-rv64/td_enroll.o > build-rv64/td_enroll.symbols
	@if rg 'td_enroll_test_|td_control_test_|td_admission_test_|td_proof_test_|td_x509_test_|td_collateral_test_|td_test_|td_wire_test_' build-rv64/td_enroll.symbols; then echo 'ERROR: test trust API in normal enrollment object'; exit 1; fi
	riscv64-linux-gnu-nm build-rv64/td_gpu_relay.o > build-rv64/td_gpu_relay.symbols
	@if rg 'td_.*test_|rv_fixture_|rv_host_' build-rv64/td_gpu_relay.symbols; then echo 'ERROR: test API in normal relay object'; exit 1; fi
	riscv64-linux-gnu-nm build-rv64/td_rm_service.o > build-rv64/td_rm_service.symbols
	@if rg 'td_.*test_|rv_fixture_|rv_host_' build-rv64/td_rm_service.symbols; then echo 'ERROR: test API in normal RM service object'; exit 1; fi

fuzz_quote: src/td_quote.c $(HEADERS) test/fuzz_quote.c
	$(CLANG) $(INC) $(WARN) -O1 -g -fsanitize=fuzzer,address,undefined src/td_quote.c test/fuzz_quote.c -o $@

fuzz: fuzz_quote
	mkdir -p corpus
	cp test/fixtures/intel-tdx-quote.dat corpus/
	./fuzz_quote -runs=100000 -max_len=16385 corpus/

fuzz_x509: $(X509) $(HEADERS) $(wildcard src/*.h) test/fuzz_x509.c $(BEARSSL_LIB)
	$(CLANG) $(INC) -Isrc $(WARN) -O1 -g -fsanitize=fuzzer,address,undefined $(X509) test/fuzz_x509.c $(BEARSSL_LIB) -o $@

fuzz-x509: fuzz_x509
	mkdir -p corpus-x509
	cp test/fixtures/certs/*.der corpus-x509/
	./fuzz_x509 -runs=100000 -max_total_time=45 -max_len=16385 corpus-x509/

fuzz_json: src/td_der.c src/td_json.c $(HEADERS) $(wildcard src/*.h) test/fuzz_json.c
	$(CLANG) $(INC) -Isrc $(WARN) -O1 -g -fsanitize=fuzzer,address,undefined src/td_der.c src/td_json.c test/fuzz_json.c -o $@

fuzz-json: fuzz_json
	mkdir -p corpus-json
	cp test/fixtures/collateral/*.json corpus-json/
	./fuzz_json -runs=100000 -max_total_time=45 -max_len=32769 corpus-json/

fuzz_pem: src/td_pem.c src/td_pem.h $(HEADERS) test/fuzz_pem.c
	$(CLANG) $(INC) -Isrc $(WARN) -O1 -g -fsanitize=fuzzer,address,undefined src/td_pem.c test/fuzz_pem.c -o $@

fuzz-pem: fuzz_pem
	mkdir -p corpus-pem
	python3 test/seed_pem.py corpus-pem
	./fuzz_pem -runs=100000 -max_total_time=45 -max_len=12289 corpus-pem/

clean:
	rm -f kat_quote kat_x509 kat_collateral kat_pem kat_admission kat_td_control kat_enroll kat_handoff fuzz_quote fuzz_x509 fuzz_json fuzz_pem
	rm -rf build-rv64
