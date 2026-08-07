ENTRY(_start)

MEMORY {
    ROM (rx) : ORIGIN = 0x80000000, LENGTH = 4K
}

SECTIONS {
    .text : ALIGN(8) {
        KEEP(*(.text.start))
        *(.text*)
        *(.rodata*)
    } > ROM

    __rom_end = .;

    /DISCARD/ : {
        *(.comment*)
        *(.note*)
        *(.eh_frame*)
        *(.riscv.attributes)
    }
}

ASSERT(__rom_end <= ORIGIN(ROM) + LENGTH(ROM), "Stage 0 exceeds 4 KiB ROM")
