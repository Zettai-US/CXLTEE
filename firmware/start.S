/* M-mode entry point - zeroes BSS, sets up stack, calls main, then WFI */

.section .text.start
.global _start

_start:
    csrw    mie, zero
    la      sp, _stack_top
    la      t0, _trap
    csrw    mtvec, t0

    /* Zero BSS */
    la      t0, __bss_start
    la      t1, __bss_end
.zero_bss:
    bgeu    t0, t1, .bss_done
    sd      zero, 0(t0)
    addi    t0, t0, 8
    j       .zero_bss
.bss_done:

    call    main

.loop:  wfi
        j       .loop

.align 4
_trap:  j       _trap
