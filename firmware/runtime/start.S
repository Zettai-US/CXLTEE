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

    .globl cxltee_teardown_ack_and_park
    .type cxltee_teardown_ack_and_park, @function
cxltee_teardown_ack_and_park:
    csrw sie, zero
    li t0, 2
    csrc sstatus, t0
    mv ra, zero
    mv sp, zero
    mv gp, zero
    mv tp, zero
    mv t0, zero
    mv t1, zero
    mv t2, zero
    mv s0, zero
    mv s1, zero
    mv a2, zero
    mv a3, zero
    mv a4, zero
    mv a5, zero
    mv a6, zero
    mv a7, zero
    mv s2, zero
    mv s3, zero
    mv s4, zero
    mv s5, zero
    mv s6, zero
    mv s7, zero
    mv s8, zero
    mv s9, zero
    mv s10, zero
    mv s11, zero
    mv t3, zero
    mv t4, zero
    mv t5, zero
    mv t6, zero
    sw a1, 0(a0)
    fence iorw, iorw
    mv a0, zero
    mv a1, zero
6:
    wfi
    j 6b
    .size cxltee_teardown_ack_and_park, .-cxltee_teardown_ack_and_park

    .section .note.GNU-stack, "", @progbits
