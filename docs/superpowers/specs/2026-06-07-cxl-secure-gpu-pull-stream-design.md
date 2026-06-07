# CXL Secure GPU Pull Stream Design

**Date:** 2026-06-07
**Repo:** `/home/5iri/ia780i_type2_vortex/`
**Target board:** BittWare IA-780i, Intel Agilex 7, R-Tile CXL Type-2 IP
**Top entity:** `rv64_cxl_fpga_top`

## Goal

Implement a no-DDR data path where a TDX VM writes encrypted data into an
FPGA CXL.mem aperture, the FPGA re-encrypts the data internally, and the GPU
pulls the re-encrypted stream from the FPGA over a CXL/PCIe visible read
window.

The guest-facing API may look like `memcpy()` into CXL memory, but the hardware
semantics are a credit-controlled stream, not random-access RAM.

## Goals and non-goals

### Goals

- **TD-friendly write path.** TD software maps a CXL.mem HDM window and writes
  data with `memcpy`, non-temporal stores, or an equivalent copy primitive.
- **No host bounce buffer.** The host CPU does not stage plaintext or
  re-encrypted ciphertext in system memory.
- **No device DDR buffer.** The accepted design uses on-chip buffering only.
  If the GPU cannot pull fast enough, the FPGA backpressures CXL.mem writes.
- **Inline re-encryption.** The FPGA decrypts TD/application ciphertext with
  K1 and re-encrypts with K2 before exposing data to the GPU pull window.
- **GPU pull.** The FPGA does not push data into the GPU. The GPU issues reads
  against an FPGA-visible read aperture and copies the returned K2 ciphertext
  into GPU memory.
- **Explicit flow control.** Software observes FPGA credits and rings
  doorbells so the write aperture is used as a stream, not as durable memory.
- **Key install over CXL.io.** Existing BAR mailbox style key install remains
  the control-plane mechanism.

### Non-goals

- Making the CXL.mem aperture behave as general-purpose random-access RAM.
- Supporting arbitrary producer/consumer rate mismatch without stalling.
- Using DDR4 spill, EMIF storage, or any other off-chip device-side buffer.
- FPGA-initiated GPU DMA writes.
- Multi-TD or multi-GPU key multiplexing.

## Current repo context

The repository already contains most primitive blocks needed for this shape:

- `key_install_mailbox.sv` provides an on-chip CXL.io/BAR mailbox for key
  installation.
- `rv64_cxl_top.sv` models Rocket/TEE key authority and key-valid outputs.
- `key_sync.sv` synchronizes K1/K2 material into the CXL HDM clock domain.
- `aes_gcm_256.sv` and `hkdf_sha256.sv` provide crypto primitives.
- `hdm_bb_interceptor.sv` is the existing K1-to-K2 style HDM crypto block, but
  its current comments and master interface assume a downstream memory
  controller.
- `stream_router.sv` already describes a post-crypto producer to GPU-read
  consumer path, but the current implementation includes DDR spill behavior.
- The active top-level currently uses boot-safe HDM error responders rather
  than a functional crypto-to-GPU stream.

The implementation should therefore adapt the existing crypto/control blocks
and replace the DDR/spill assumptions with a no-spill streaming queue.

## Architecture

```
TDX VM software
  |
  | memcpy / non-temporal stores to mapped CXL.mem HDM ingress aperture
  v
R-Tile CXL.mem ingress
  |
  v
HDM stream ingress + crypto
  - accept writes only when keys are valid and FIFO credit exists
  - decrypt K1 ciphertext internally
  - encrypt K2 ciphertext internally
  - never expose plaintext outside FPGA internal wires
  |
  v
On-chip post-crypto FIFO
  |
  v
GPU pull read aperture
  |
  | GPU peer reads / CUDA copy engine / GPU kernel loads, platform permitting
  v
GPU memory
```

Control plane:

```
TD runtime / trusted orchestration software
  |
  | CXL.io BAR writes and reads
  v
key_install_mailbox + stream control/status registers
  |
  v
Rocket/TEE key authority and FPGA stream controller
```

The design uses three visible regions:

| Region | Accessor | Purpose |
|---|---|---|
| CXL.mem ingress HDM window | TD VM | Write-only streaming input. Looks mmap-able, but is not durable RAM. |
| CXL.io control BAR | TD runtime / trusted orchestration software | Key install, credits, doorbells, errors, reset/quiesce. |
| GPU pull read aperture | GPU / CUDA path | Read-only stream output carrying K2 ciphertext. |

For v1, the CXL device is assumed to be VFIO-assigned to the TDX VM. The TD
runtime owns the ingress window and control BAR. If later software chooses to
split orchestration between host and TD, that must preserve the same key
confidentiality boundary and must not require host-visible plaintext.

## Data semantics

The ingress HDM address is interpreted as a stream offset. The simplest
software contract is in-order writes and in-order GPU reads. The FPGA tracks:

- `producer_bytes`: bytes accepted from TD into the crypto ingress.
- `crypto_bytes`: bytes re-encrypted into the post-crypto FIFO.
- `consumer_bytes`: bytes returned through the GPU pull aperture.
- `fifo_credits`: free bytes or beats in the on-chip queue.

For the first implementation, software writes chunks no larger than the
available FIFO credit. If a write arrives while keys are invalid or FIFO space
is unavailable, the FPGA deasserts write readiness so the CXL IP applies
backpressure. Reads past `crypto_bytes` return an error response and set a
sticky underrun bit.

The design is intentionally not coherent RAM. Reads from the TD ingress window
are rejected. Random writes are either rejected or treated as protocol errors;
the accepted v1 behavior is strict in-order stream writes.

## Software contract

The TD-side copy path is wrapped by a runtime helper so application code can
still call a memcpy-like operation:

```c
int fpga_secure_memcpy_to_gpu(void *gpu_dst, const void *td_src, size_t nbytes)
{
    install_or_check_keys();

    while (nbytes != 0) {
        size_t chunk = wait_for_fpga_credits(nbytes);

        memcpy_nt(cxl_ingress_window, td_src, chunk);
        sfence_after_wc_or_nt_store();
        ring_fpga_producer_doorbell(chunk);

        schedule_gpu_pull(gpu_dst, fpga_gpu_pull_window, chunk);

        td_src = (const char *)td_src + chunk;
        gpu_dst = (char *)gpu_dst + chunk;
        nbytes -= chunk;
    }

    return wait_for_completion_or_error();
}
```

The actual store primitive should use a mapping/cache policy that causes writes
to reach the CXL device promptly. Normal write-back cached mappings are not the
intended transfer mode. The runtime should use WC/UC mapping, non-temporal
stores, or the platform-specific equivalent and then issue the required fence
before ringing the doorbell.

## GPU pull validation requirement

Before adding crypto complexity, the implementation must prove that this
platform allows the GPU to pull from the FPGA aperture:

1. Build a fixed-pattern FPGA read window.
2. Have the GPU read that window using the intended CUDA or peer-read path.
3. Verify the pattern in GPU memory or in a CUDA kernel.

If GPU peer reads from the FPGA aperture are not possible on the platform, the
design cannot satisfy the GPU-pull requirement without changing the data path.
The fallback would be FPGA push DMA or host-mediated copy, both outside this
accepted design.

## RTL component plan

### Stream ingress crypto block

Create or adapt a focused block for the write-only CXL.mem ingress path:

- Slave side connects to R-Tile HDM AXI writes.
- Reads return error responses.
- Writes require `keys_valid` and FIFO credit.
- Performs K1 decrypt followed by K2 encrypt.
- Emits one post-crypto stream beat per accepted cacheline/beat.
- Reports auth failure, protocol violation, and FIFO-full stalls.

This can reuse AES-GCM primitives and selected logic from `hdm_bb_interceptor`,
but the public interface should not pretend that there is a downstream memory
controller.

### No-spill stream router

Change the stream router concept to an on-chip FIFO-only module:

- Write side accepts post-crypto beats.
- Read side serves the GPU pull aperture.
- No DDR master interface.
- FIFO full applies upstream backpressure.
- FIFO empty plus GPU read produces an underrun error response.
- Status registers expose fill level, credits, producer offset, consumer
  offset, and sticky errors.

### Control/status registers

Expose a compact control page on the existing CXL.io BAR path:

| Register | Direction | Meaning |
|---|---|---|
| `KEY_MAILBOX` | host write/read status | Existing key install payload/status. |
| `STREAM_CREDITS` | host read | Bytes or beats currently writable to ingress. |
| `PRODUCER_DOORBELL` | TD/runtime write | Number of bytes the TD/runtime just wrote. |
| `GPU_PULL_DOORBELL` | TD/runtime write | Number of bytes the runtime has scheduled for GPU pull. |
| `STREAM_STATUS` | TD/runtime read | idle/running/quiescing/error state. |
| `STREAM_ERROR` | TD/runtime read/write-1-clear | underrun, overrun attempt, bad order, auth error, key invalid. |
| `STREAM_RESET` | TD/runtime write | reset FIFO and stream counters after quiesce. |

The exact offsets can follow the existing BAR decode style once the RTL wiring
is being edited.

## Error handling

| Condition | RTL behavior | Software behavior |
|---|---|---|
| Keys not installed | Backpressure or reject ingress writes; set key-invalid status. | Install keys and retry before data movement. |
| FIFO full | Deassert write readiness. | Stop issuing chunks until credits return. |
| GPU underrun | Return read error for the offending beat and set sticky underrun. | Stop GPU pull, inspect counters, restart stream after reset. |
| TD writes out of order | Reject or flag protocol error. | Runtime must write strictly in order for v1. |
| Auth failure in crypto | Stop stream, set auth error, keep data from GPU aperture. | Tear down session and re-key. |
| Re-key requested with live data | Reject re-key while FIFO is non-empty or crypto is busy. | Wait for idle before installing new keys. |

## Testing plan

1. **Unit test no-spill FIFO.** Verify credit accounting, in-order read/write,
   full backpressure, empty underrun, reset, and sticky error clearing.
2. **Unit test ingress protocol.** Verify reads are rejected, writes before
   keys-valid do not enter the FIFO, and out-of-order writes are flagged.
3. **Crypto known-answer test.** Feed known K1 ciphertext and verify K2
   ciphertext after re-encryption.
4. **Top-level structural check.** Assert that HDM channel 0 is no longer
   connected to DECERR only, stream router has no DDR spill master, and CXL.io
   control registers remain reachable.
5. **GPU pull smoke test.** Fixed-pattern aperture first, then post-crypto FIFO
   data, then full TD-to-GPU copy.
6. **Backpressure test.** Hold GPU reads idle, write until FIFO fills, and
   verify CXL.mem write readiness deasserts instead of dropping data.

## Success criteria

- FPGA enumerates as a CXL Type-2 device and does not regress link bring-up.
- Host software can install keys over the BAR mailbox.
- TD/runtime can copy chunks into the HDM ingress window using the credit
  protocol.
- The FPGA re-encrypts from K1 to K2 without using DDR or host staging.
- GPU can pull data from the FPGA read aperture into GPU memory.
- FIFO full produces backpressure; FIFO empty produces a detectable underrun.
- No active RTL path uses EMIF/DDR as a stream spill or bounce buffer.

## Implementation boundary

This design supersedes the earlier DDR-spill `stream_router` direction for the
accepted no-DDR path. The next step is an implementation plan that first proves
GPU pull from a fixed-pattern FPGA aperture, then wires the no-spill stream and
crypto path incrementally.
