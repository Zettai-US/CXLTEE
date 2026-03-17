/* M-mode entry point - sets up stack, calls main, then WFI */

.section .text.start
.global _start

_start:
    csrw    mie, zero
    la      sp, _stack_top
    la      t0, _trap
    csrw    mtvec, t0
    call    main

.loop:  wfi
        j       .loop

.align 4
_trap:  j       _trap
