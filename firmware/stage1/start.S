.section .text.start
.global _start
.global stage1_trap

_start:
    csrw    mie, zero
    la      sp, __stack_top
    la      t0, stage1_trap
    csrw    mtvec, t0

    /* Restore mutable initialized data from the measured immutable LMA. */
    la      t0, __data_load_start
    la      t1, __data_start
    la      t2, __data_end
1:
    bgeu    t1, t2, 2f
    lbu     t3, 0(t0)
    sb      t3, 0(t1)
    addi    t0, t0, 1
    addi    t1, t1, 1
    j       1b
2:
    la      t0, __bss_start
    la      t1, __bss_end
3:
    bgeu    t0, t1, 4f
    sd      zero, 0(t0)
    addi    t0, t0, 8
    j       3b
4:
    fence   rw, rw
    call    stage1_main

stage1_trap:
    csrw    mie, zero
    /* A Runtime S-mode fault must revoke hardware admission, not merely park
     * the hart while a previously established RUN session remains live. */
    li      t0, 0x47fff0084
    li      t1, 0x7f
    sw      t1, 0(t0)
    fence   iorw, iorw
5:
    wfi
    j       5b

.section .note.GNU-stack,"",@progbits
