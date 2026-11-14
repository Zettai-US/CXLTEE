.section .text.start
.globl _start
_start:
    csrw mie, zero
    li t0, 0x80040000
    li t1, 0x1122334455667700
    li t2, 16
1:  sd t1, 0(t0)
    addi t0, t0, 8
    addi t1, t1, 1
    addi t2, t2, -1
    bnez t2, 1b
    fence iorw, iorw
    fence.i
#ifndef NO_FLUSH
    li t0, 0x02010200
    li t1, 0x80040000
    sd t1, 0(t0)
    fence iorw, iorw
    addi t1, t1, 64
    sd t1, 0(t0)
    fence iorw, iorw
#endif
    li t0, 0x47fff0030
    li t1, 0x5ffe0001
    sw t1, 0(t0)
    fence iorw, iorw
2:  wfi
    j 2b
