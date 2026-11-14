# Actual Rocket cache-drain diagnostic

This is a simulation-only diagnostic firmware, not a boot image for the card.
It writes two known cache lines to private runtime RAM through the real Rocket
core. The negative variant executes only FENCE/FENCE.I; the positive variant
also issues synchronous inclusive-cache flush64 operations at 0x02010200.
The observer requires every expected 64-bit write and both successful AXI
responses before the program's completion marker. It neither forces CPU state
nor substitutes a fake core. Root verification/provisioning are outside scope.

Observed on the frozen managed 350 MHz design:

- No flush: expected `CACHE_DRAIN_MISSING`, zero RAM writes/responses.
- Explicit flush: `ACTUAL_ROCKET_L2_DRAIN_PASS`, 16 matching words, two responses.

`probe.S` and `probe.ld` produce the small Stage1 replacement. Compile twice
with riscv64-linux-gnu-gcc, adding `-DNO_FLUSH` for the negative case; use
`-nostdlib -static -march=rv64imac_zicsr_zifencei -mabi=lp64` and the supplied
linker script. Convert the binary to sequential little-endian 64-bit readmemh
words in `rv64/stage1.hex`, in separate copies of the normal simulation memory
directory. All other boot memory fixtures remain unchanged.

Build `tb_cache_drain.sv` with Verilator `--binary --timing --assert`, the
actual project's generated DigitalTop/filelist/memory macros, production
`rv64_cxl_top`, security island, private clock and reset_sync, plus the
integrated private harness and external PLL/SDM service models. Run the same
executable in each memory directory. Do not disable the TileLink assertions.
This isolated test establishes cache writeback behavior; the corrected signed
Stage1 and actual enrollment runtime must separately pass integrated boot.
