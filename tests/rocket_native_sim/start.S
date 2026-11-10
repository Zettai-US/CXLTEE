.section .text.start,"ax"
.globl _start
_start:
 la sp, __stack_top
 la t0, trap
 csrw mtvec, t0
 la t0, __bss_start
 la t1, __bss_end
1: bgeu t0,t1,2f
 sd zero,0(t0)
 addi t0,t0,8
 j 1b
2: call main
3: wfi
 j 3b
.balign 4
trap:
 li t0,0x47ffc1000
 li t1,0xdead
 sw t1,0(t0)
 csrr t1,mcause
 sw t1,4(t0)
 csrr t1,mepc
 sw t1,8(t0)
 j 3b
