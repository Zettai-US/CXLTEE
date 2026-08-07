.section .text.start
.global _start
.global stage0_fail_stop

_start:
    csrw    mie, zero
    la      t0, stage0_fail_stop
    csrw    mtvec, t0
    call    stage0_authorize_handoff
    beqz    a0, stage0_fail_stop
    jr      a0

stage0_fail_stop:
    csrw    mie, zero
1:
    wfi
    j       1b

.section .note.GNU-stack,"",@progbits
