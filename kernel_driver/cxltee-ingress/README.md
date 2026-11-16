# TD ciphertext ingress

This optional kernel module binds only an explicitly named 2-MiB ivshmem BAR,
paired with QEMU's `x-cxltee-ciphertext-ingress` backend at DPA 2 MiB. It
rejects the separate 16-GiB output view. Module loading maps the aperture but
does not read or write FPGA memory. It has no userspace read, write, mmap or
ioctl interface and never enables PCI bus mastering or resets a function.

The internal trusted driver must first authenticate its session, seal a page
using `cxlteeProviderSealIngress`, and obtain the firmware's matching encrypted
RESERVE reply. Publication checks the owner, increasing reservation ID,
aligned bounded DPA range, public record shape and padding. These checks do
not validate a GCM tag or establish admission. The TD kernel/caller is trusted
to pass only private ciphertext storage and keep it immutable during the call.

Each 4,352-byte record uses 68 full 64-byte MOVDIR64B stores and an SFENCE.
TDX and MOVDIR64B support are mandatory. There is no partial-store fallback,
CXL readback, plaintext producer or GPU completion shortcut. The function
return means only that the CPU issued and fenced these stores. The caller
still needs the firmware's authenticated result, real native GPU consumption,
and drain before release/reuse; uncertainty requires retaining ownership.

The mapping and store behavior still require physical qualification with the
matched QEMU, FPGA image and runtime. A successful module build or bounds test
does not establish CXL delivery, GPU authentication or full E2E performance.

`make test` checks every aligned record placement in the bounded aperture,
overflow and wrong-window rejection, fixed envelope bytes, and all padding
under ASan/UBSan. Ciphertext/tag corruption deliberately remains acceptable
to the shape check; only the FPGA authenticates the record. The module also
builds against the candidate TD's Ubuntu 6.8.0-106-generic headers with GCC 13.
Neither check loads the module or accesses the card.
