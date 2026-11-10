ENTRY(_start)
MEMORY {
    ROM (rx) : ORIGIN = 0x80040000, LENGTH = 256K
    DATA (rw) : ORIGIN = 0x80080000, LENGTH = 44K
    STACK (rw) : ORIGIN = 0x8008c000, LENGTH = 16K
}
PHDRS { text PT_LOAD FLAGS(5); data PT_LOAD FLAGS(6); stack PT_LOAD FLAGS(6); }
SECTIONS {
    /* Static linkage resolves these const function/curve tables at link time. */
    .text : { KEEP(*(.text.start)) *(.text*) *(.rodata*) *(.srodata*) *(.data.rel.ro*) } > ROM :text
    .data : { __global_pointer$ = . + 0x800; *(.data*) *(.sdata*) *(.got*) } > DATA :data
    .bss (NOLOAD) : { *(.bss*) *(.sbss*) *(COMMON) . = ALIGN(16); __bss_end = .; } > DATA :data
    .stack (NOLOAD) : { __stack_bottom = .; . += 16K; __stack_top = .; } > STACK :stack
    /DISCARD/ : { *(.comment*) *(.note*) *(.eh_frame*) *(.riscv.attributes) }
}
ASSERT(__bss_end <= 0x8008b000, "TEST writable objects exceed 44 KiB; preserve the stack guard")
ASSERT(__stack_bottom == 0x8008c000 && __stack_top == 0x80090000, "TEST stack must remain 16 KiB")
