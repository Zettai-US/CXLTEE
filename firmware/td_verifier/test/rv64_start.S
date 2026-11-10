    .section .text.start
    .globl _start
_start:
    .option push
    .option norelax
    la gp, __global_pointer$
    .option pop
    la t0, __stack_bottom
    la t1, __stack_top
    li t2, 0xa5
1:  sb t2, 0(t0)
    addi t0, t0, 1
    bltu t0, t1, 1b
    la sp, __stack_top
#ifdef TEST_STACK_OVERFLOW
    /* Negative control: the first nested frames must hit the unmapped guard. */
    la sp, __stack_bottom
    addi sp, sp, 16
#endif
    call main
    li a7, 93
    ecall
2:  j 2b
    .section .note.GNU-stack, "", @progbits
