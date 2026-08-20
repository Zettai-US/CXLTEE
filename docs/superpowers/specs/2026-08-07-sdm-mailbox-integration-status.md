# Agilex 7 SDM Mailbox Integration Status

## Corrected security boundary

The SDM configuration-evidence and entropy services are separate security
dependencies even though both are served by the SDM:

1. SDM-backed configuration evidence is the secure-boot root predicate.
2. Runtime SPDM/session entropy comes from an independent validated provider.

The historical `common/rv64/sdm_mailbox.sv` interface is not a production
entropy source. It models a private `CMD/STATUS/RDATA` protocol and incorrectly
treats command `0x10` as `GET_RANDOM`; the real command at `0x10` is
`GET_IDCODE`. The generated Quartus Mailbox Client instead uses FIFO word
addresses `0/1/2` for command data/EOP/space and `5/6` for response data/fill.

Altera's current Arm Trusted Firmware source defines the Firmware
Cryptographic Service command `MBOX_FCS_RANDOM_GEN = 0x80`. Its synchronous
binding sends a zero-argument direct command and requires exactly eight
response words (32 bytes). This is a real SDM RNG service; it is not the
historical shim command and it does not assert authenticated-configuration
evidence.

The production replacement therefore has two explicit fail-closed adapters:

- an SDM evidence gate consuming authenticated-configuration, lifecycle,
  debug-lock, evidence-valid, and configuration-measurement inputs;
- a generic entropy adapter that refuses a missing/erroring provider and
  applies basic continuous health checks before returning complete output.

Simulation may model either boundary only through explicit test inputs. Such a
test validates consumer behavior and is not evidence of production SDM or TRNG
integration.

`common/rv64/gen_sdm_mailbox.tcl` now instantiates the complete
`altera_s10_mailbox_client` for the exact `AGIB023R18A1E2VR0` project part with
`HAS_OFFLOAD=1`. Its 64-bit crypto AXI manager is connected inside the generated
subsystem to a dedicated 64 KiB single-port on-chip memory. That AXI interface
is not exported, the memory editor is disabled, and the QSF names only the new
mailbox/private-workspace IP. The top-level integration uses the regenerated
`sdm_mailbox_hw` system, not the historical shim or the earlier direct-only
core/endpoint composition.

Stage 1 drives the real FIFO protocol through `sb_sdm_rng`: it emits command
`0x80` with a rolling job ID, accepts only an error-free matching eight-word
response with exact SOP/EOP framing, and returns either the complete requested
byte count or a fully cleared destination. Runtime also implements the FCS
P-384 signer adapter: it imports an SDM-wrapped identity object, proves the
imported key matches the provisioned leaf public key with a local challenge,
signs only SHA-384 SPDM digests, and closes/wipes the FCS context on failure.
The device SPDM responder, reverse courier, and producer-key derivation are
integrated and locally tested. The checked-in identity remains deliberately
empty, so deployment still fails closed until a real wrapped key object and
matching certificate chain are provisioned. Embedding a plaintext private key
in Runtime Firmware remains forbidden.

## Current status and remaining production blockers

The earlier unknown-part blocker is retired on this host: Quartus Pro 25.1
generated the complete Mailbox Client, FCS offload endpoint, private workspace,
and interconnect for `AGIB023R18A1E2VR0` on 2026-08-12. The earlier v12 build was
intentionally stopped because it had already consumed the obsolete direct-only
mailbox outputs. A corrected full compile has not yet produced a fitted SOF;
generated RTL is not live-hardware proof.

The production blockers are now narrower and explicit:

1. sample command `0x80` on the IA-780i and run the hardware entropy failure
   injections;
2. provision and authenticate the actual FPGA programming image under the
   device lifecycle policy;
3. retrieve and independently verify the SDM device certificate and signed
   configuration measurement (SPDM-over-MCTP command `0x194`, or the documented
   attestation commands) before admitting Runtime Firmware;
4. prove the exact configuration measurement changes when Stage 1 or security
   RTL changes;
5. provision an actual SDM-wrapped device identity and matching chain, then
   demonstrate the locally tested P-384 responder flow against a real TD without
   exposing the private key or the FCS workspace to Runtime Firmware or a
   host-visible address space;
6. build, authenticate, and flash a corrected SOF containing the regenerated
   offload topology.

## Acceptance gate

The SDM-root task is complete only when:

1. the exact production bitstream is authenticated by the device security
   lifecycle;
2. the production top receives non-forgeable authenticated-configuration,
   lifecycle, and debug-lock evidence from the hard security boundary;
3. changing Stage 1 or security RTL changes the attested configuration
   measurement;
4. missing, development, debug-unlocked, zero-measurement, and dropped evidence
   all keep or return the boot policy to fail-stop;
5. any generated Mailbox Client uses the documented FIFO protocol and rejects
   malformed, error, and truncated responses.

The entropy task is separately complete only when:

1. a production on-device TRNG or approved provisioned-secret/DRBG binding is
   identified and integrated;
2. startup and continuous health checks fail closed;
3. firmware receives the requested byte count or no bytes at all;
4. reset and session teardown erase DRBG/session state;
5. hardware samples and failure injection pass the entropy acceptance tests.

Host and RV64 tests cover correct command/header construction, exact-length
responses, rolling job IDs, multi-command requests, timeout, SDM error, wrong
job ID, short response, and malformed SOP/EOP. These tests validate the driver
and consumer boundary; they are not evidence that the board's SDM service has
responded.

Vendor references:

- [Commands and Responses](https://docs.altera.com/r/docs/683673/26.1/agilextm-7-configuration-user-guide/commands-and-responses)
- [Operation Commands](https://docs.altera.com/r/docs/683510/24.2/mailbox-client-with-avalon-streaming-interface-ip-user-guide/operation-commands)
- [Using the Mailbox Client IP](https://docs.altera.com/r/docs/683290/25.1.1/mailbox-client-ips-user-guide/using-the-mailbox-client-ip)
- [Altera Arm Trusted Firmware FCS binding](https://github.com/altera-fpga/arm-trusted-firmware/blob/2ea5afda7f34774ddcc677fb3a728fa57f780a1e/plat/intel/soc/common/sip/socfpga_sip_fcs.c)
- [Altera Device Security Software Services](https://github.com/altera-fpga/device-security-software-services)
