# Secure-RAM Checker Hierarchy Scope Design

## Problem

The seed-1 Quartus fit completed successfully and all five protected buffers
were implemented as exact-size physical M20Ks.  The post-fit gate nevertheless
failed because it searched the entire fitter report for the generic Quartus
substring `Decoder_2~`.  The only matching nodes were
`u_attest_mailbox|EnabledDecoder_2~SynDup_*` entries in a routing-congestion
table.  They are ordinary attestation-mailbox address decoders and are not a
secure-RAM fallback.

## Required behavior

The post-fit gates must continue to reject the known register/decoder fallback
names when those names occur within the protected data path rooted at
`u_hdm0_secure_writer`.  The same generic names outside that hierarchy must not
fail the build.  Existing exact geometry and physical `M20K` /
`ALTERA_SYNCRAM` requirements for all five protected buffers remain unchanged.

## Design

Both post-fit checkers will evaluate forbidden-node patterns one report line at
a time and only on lines containing `u_hdm0_secure_writer`.  This preserves the
original fail-closed check at its intended trust boundary while excluding
unrelated Quartus-generated decoders elsewhere in the design.

Regression fixtures will prove both sides of the boundary:

- an unrelated `u_attest_mailbox|EnabledDecoder_2~SynDup_*` line is accepted;
- a `u_hdm0_secure_writer|Decoder_2~*` line remains rejected;
- all existing missing-RAM, wrong-size, non-M20K, and legacy register-bank
  rejection tests remain green.

## Build continuation

After the tests pass, run both post-fit checkers against the completed seed-1
fit report.  If they pass, relaunch the normal detached seed-1 build so the
standard script executes its complete proof order and produces a fresh SOF:
preflight, synthesis, fit, post-fit gate, STA, timing/security gates, and
assembler.  A manually assembled artifact from a partially accepted run is not
considered signoff evidence.

## Fitter-generated copies of reviewed virtual-output sources

Quartus may physically duplicate a reviewed source register to reduce fanout.
The unconstrained-output report then appends the exact terminal suffix
`~DUPLICATE` even though the logical source and its hierarchy are unchanged.
The `crypto_ready` policy therefore accepts that suffix only after each of the
three complete approved key-vault source paths.  The hierarchy, leaf signal,
role count, target, and end-of-string anchor remain mandatory.  Other suffixes,
additional hierarchy components, unreviewed sources, or extra/missing roles
remain failures.  This is report-name normalization, not an RTL timing
exception or a relaxation of the security equation.

## Physical lifecycle fanout boundary

The fitted timing report revealed that several objects described as local
zeroize registers were Verilog wire aliases.  `keep`, `preserve`, and
`MAX_FANOUT` on a wire do not create a sequential timing boundary.  As a
result, lifecycle state directly selected the clear muxes of hundreds of GHASH
arithmetic registers.

AES therefore captures raw zeroize into separate control, secret, buffer,
lane, and GHASH branch registers with asynchronous assertion and synchronous
release.  Each GHASH multiplier similarly
captures its lane cancellation into one control register and six stage-local
registers.  These registers are preserved, not merged, and marked
`DONT_RETIME`; each stage-local bit drives only its nearby pipeline cluster.
Raw zeroize continues to close public ready/valid outputs in the assertion
cycle, while asynchronous assertion ensures every private clear branch is
active at the next clock edge.  Ready stays low until the registered scrub
request releases, so a post-zeroize request cannot be acknowledged and lost.
