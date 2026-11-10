OUTPUT_ARCH(riscv)
ENTRY(_start)
MEMORY { PRIVATE (rwx) : ORIGIN = 0x80000000, LENGTH = 256K }
SECTIONS {
 . = ORIGIN(PRIVATE);
 .text : { *(.text.start) *(.text*) } > PRIVATE
 .rodata : { *(.rodata*) } > PRIVATE
 .data : { *(.data*) *(.sdata*) } > PRIVATE
 . = ALIGN(8);
 __bss_start = .;
 .bss : { *(.bss*) *(.sbss*) *(COMMON) } > PRIVATE
 . = ALIGN(8); __bss_end = .;
 __stack_top = ORIGIN(PRIVATE)+LENGTH(PRIVATE);
 ASSERT(__bss_end < __stack_top-8192, "fixture too large")
}
