ENTRY(_start)
SECTIONS { . = 0x80001000; .text : { *(.text.start) *(.text*) } /DISCARD/ : { *(.note*) *(.riscv.attributes) } }
