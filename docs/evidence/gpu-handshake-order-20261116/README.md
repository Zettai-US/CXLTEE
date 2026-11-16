# GPU identity validation before session establishment

The two-phase image (SHA256 `54c64ea402a7877c2636ccf273a74fe573cd28bc133391ff1bb01bcfad9a9285`)
reached boot control keys on the physical FPGA. Its GPU completed SPDM FINISH,
but GSP did not acknowledge the secrets-derived boot token. No GPU measurement
or data-record authorization succeeded in that attempt.

The trace has FINISH at guest time 59.663175 s and the four-second GSP wait
expiring at 111.759872 s. It does not isolate where the intervening time was
spent. The vendor requester validates certificates before KEY_EXCHANGE and
verifies its signature before FINISH. The old runtime instead performed both
checks after FINISH. The new verified-open API moves these checks before
session establishment without changing the root, certificate, signature,
measurement, clock or data-plane authorization policies.

The vendor default heartbeat period is four seconds, but the driver separately
enables heartbeat enforcement later. The interval alone therefore does NOT
prove a heartbeat timeout caused the boot failure. This is a corrected order
and a physical diagnostic candidate, not a confirmed root-cause claim.

Handshake, end-to-end session and private RM session KATs pass. New SHA384
cases verify chain validation before KEY_EXCHANGE, refusal before FINISH on
bad chain/peer signature, FINISH failure secret erasure, and matching responder
exporter secrets. The signed RV64 runtime passes executable/private-workspace
layout checks (124,384-byte ELF image, 16-KiB stack reservation). These are not
physical performance or RQ4 outcomes. The subsequent physical attempt failed
at KEY_EXCHANGE after 4.498765 seconds of certificate validation. Public
delay controls and the next prevalidated-identity repair are retained in
`../gpu-boot-window-20261116/`; this revision did not complete provisioning.
