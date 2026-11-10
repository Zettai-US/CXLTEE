    .section .text
    .globl _start
_start:
    la sp, test_boot_stack_top
    call main
    li a7, 93
    ecall
1:  j 1b

    /* Preserve the original stack so the C inspector never overwrites the
     * evidence in the alternate stack. Keep a live 32-byte frame as a guard. */
    .globl run_on_stack
run_on_stack:
    addi sp, sp, -48
    sd ra, 0(sp)
    sd s0, 8(sp)
    sd s1, 16(sp)
    sd s2, 24(sp)
    sd s3, 32(sp)
    mv s0, sp
    mv s1, a0
    mv s2, a1
    mv s3, a3
    mv sp, a1
    addi sp, sp, -32
    li t0, 0x1122334455667788
    sd t0, 0(sp)
    sd t0, 8(sp)
    sd t0, 16(sp)
    sd t0, 24(sp)
    jalr ra, a2, 0
    beqz s3, 2f
    mv a0, s1
    call cxltee_scrub_retired_stack
2:  mv sp, s0
    ld ra, 0(sp)
    ld s0, 8(sp)
    ld s1, 16(sp)
    ld s2, 24(sp)
    ld s3, 32(sp)
    addi sp, sp, 48
    ret

#ifdef TEST_SCRUB_NOOP
    .globl cxltee_scrub_retired_stack
cxltee_scrub_retired_stack:
    ret
#endif

    .section .bss
    .balign 16
test_boot_stack:
    .skip 16384
test_boot_stack_top:
    .section .note.GNU-stack, "", @progbits
