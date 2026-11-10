    .section .text.cxltee_scrub_retired_stack, "ax", @progbits
    .globl cxltee_scrub_retired_stack
    .type cxltee_scrub_retired_stack, @function
/* RV64 lp64/imac only: no red zone, no FP/vector secret state. Called after
 * the out-of-line C crypto operation returns. Never allocate a frame here:
 * erase [a0 = linker stack bottom, entry sp), preserving the live caller.
 * Caller-saved registers are also cleared. ABI-preserved registers have
 * already been restored by the returning C operation. */
cxltee_scrub_retired_stack:
    mv t0, a0
1:  bgeu t0, sp, 2f
    sb zero, 0(t0)
    addi t0, t0, 1
    j 1b
2:  fence rw, rw
    mv a0, zero
    mv a1, zero
    mv a2, zero
    mv a3, zero
    mv a4, zero
    mv a5, zero
    mv a6, zero
    mv a7, zero
    mv t0, zero
    mv t1, zero
    mv t2, zero
    mv t3, zero
    mv t4, zero
    mv t5, zero
    mv t6, zero
    ret
    .size cxltee_scrub_retired_stack, .-cxltee_scrub_retired_stack
    .section .note.GNU-stack, "", @progbits
