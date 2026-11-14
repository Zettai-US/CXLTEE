# CPU versus FPGA RTL AES-256-GCM primitive measurement

CPU results are actual single-core measurements on 6787p. FPGA-side results
are deterministic cycle counts from the project's real `aes_gcm_256` RTL,
not a physical board measurement. A 325 MHz conversion is a **hypothetical
full-rate core projection**, not measured FPGA throughput or timing closure.
The composed design's half-rate enable must be accounted for separately.

The measured core is instantiated for K1 authentication. Its encryption mode
is a primitive control; the native K2 producer uses `hdm_record_encrypt` and
is not measured by this standalone experiment. CXL, DDR, key provisioning,
record admission, zeroization and GPU consumption are excluded.

## Protocol

- AES-256-GCM; 96-bit IV; 128-bit tag; AAD 0 or 128 bytes.
- Payloads 256 B, 1/4/16/64 KiB. Sizes other than 4 KiB are standalone
  primitive sensitivity controls, not new native record formats.
- Shared public fixtures generated independently with Python cryptography.
  Both implementations must reproduce every ciphertext/tag and decrypted
  plaintext. Both reject a changed tag and changed ciphertext for every size
  and AAD. These public benchmark keys must never be deployment keys.
- Persistent key schedule in both paths, key loading excluded. The RTL's
  per-record H preparation remains included in start-to-done cycles.
- CPU: three shuffled cohorts, two warmups plus ten measured samples per
  configuration/cohort; each sample lasts at least 100 ms. One CPU pinned
  to core 63; buffers/context allocation and final-output checking excluded.
  Every timed decrypt checks authentication success. Timed encryption uses
  globally increasing IVs (including warmups); decrypt reuses a fixed valid
  fixture. Replay policy is outside this primitive benchmark.
- RTL: three positive repeats per configuration, plus two decryption
  mutations. The driver obeys ready/valid with no added source stalls.
  Timing is the rising-edge difference from accepted start to done; decrypt
  must assert its final verdict. Internal plaintext outputs are captured
  privately and are not considered accepted before a successful verdict.
- Reused host buffers, shared machine, no reserved cores or fixed CPU clocks.
  The ongoing LLM campaign is recorded as concurrent work. CPU percentile
  spread is not a confidence interval or a controlled cross-machine result.

## Reproduce

From the project root, use an empty output directory. Dependencies are
Verilator, C++17, OpenSSL development headers, Python cryptography, NumPy,
and matplotlib. Freeze the three RTL dependencies and record their hashes.

```sh
python3 benchmarks/crypto_compare/generate_fixtures.py /tmp/crypto-fixtures
c++ -O3 -std=c++17 benchmarks/crypto_compare/measure_cpu.cpp -lcrypto -o /tmp/measure_cpu
/tmp/measure_cpu /tmp/crypto-fixtures 63 > /tmp/cpu.jsonl
verilator --cc --exe --build -j 2 -Wno-fatal --top-module aes_gcm_256 \
  --Mdir /tmp/crypto-obj -CFLAGS '-O3' \
  "$PWD/hardware_test_design/common/rv64/aes_gcm_256.sv" \
  "$PWD/hardware_test_design/common/rv64/ghash4_lookahead.sv" \
  "$PWD/hardware_test_design/common/rv64/ghash_gf128_mul_pipe.sv" \
  "$PWD/benchmarks/crypto_compare/measure_rtl.cpp"
/tmp/crypto-obj/Vaes_gcm_256 /tmp/crypto-fixtures > /tmp/rtl.jsonl
python3 benchmarks/crypto_compare/analyze.py /tmp --figures /tmp/crypto-figures
```

Analysis rejects missing/duplicate configurations, failed verification,
incomplete cohorts, nondeterministic RTL latencies and missing negative
controls. It generates separate CPU ns/byte and RTL cycles/byte panels,
raw-unit comparison tables, and explicitly labeled 325 MHz projections.
The paper artifact contains frozen sources, raw samples, source hashes,
fixture manifest and the measured host environment.
