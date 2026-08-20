    .section .text.start, "ax", @progbits
    .globl _start
    .type _start, @function
_start:
    csrw sie, zero
    la t0, runtime_trap
    csrw stvec, t0
    mv s0, a0

    /* The signed flat image stores .data in Runtime RX memory.  Copy it to
     * the private RW/NX workspace before entering C. */
    la t0, __data_load_start
    la t1, __data_start
    la t2, __data_end
1:
    bgeu t1, t2, 2f
    lbu t3, 0(t0)
    sb t3, 0(t1)
    addi t0, t0, 1
    addi t1, t1, 1
    j 1b

2:
    la t1, __bss_start
    la t2, __bss_end
3:
    bgeu t1, t2, 4f
    sb zero, 0(t1)
    addi t1, t1, 1
    j 3b

4:
    fence rw, rw
    mv a0, s0
    call runtime_main
    j runtime_fail_stop
    .size _start, .-_start

    .globl runtime_fail_stop
    .type runtime_fail_stop, @function
runtime_fail_stop:
    csrw sie, zero
    li t0, 0x47fff0084
    li t1, 0x7f
    sw t1, 0(t0)
    fence iorw, iorw
5:
    wfi
    j 5b
    .size runtime_fail_stop, .-runtime_fail_stop

    .globl runtime_trap
    .type runtime_trap, @function
runtime_trap:
    j runtime_fail_stop
    .size runtime_trap, .-runtime_trap

    .section .note.GNU-stack, "", @progbits
