ENTRY(_start)

MEMORY {
    TCM (rwx) : ORIGIN = 0x80001000, LENGTH = 128K
}

PHDRS {
    text PT_LOAD FLAGS(5);
    data PT_LOAD FLAGS(6);
}

SECTIONS {
    .text : ALIGN(8) {
        KEEP(*(.text.start))
        *(.text*)
        *(.rodata*)
        *(.srodata*)
    } > TCM :text

    .data : ALIGN(8) {
        *(.sdata*)
        *(.data*)
        /* BearSSL's resolved vtable references use a static GOT.  Fold it
         * into the non-executable data segment; the ELF policy separately
         * requires that no dynamic relocations remain. */
        *(.got)
        *(.got.*)
    } > TCM :data

    .bss (NOLOAD) : ALIGN(8) {
        __bss_start = .;
        *(.sbss*)
        *(.bss*)
        *(COMMON)
        . = ALIGN(8);
        __bss_end = .;
    } > TCM :data

    __image_end = .;
    __stack_top = ORIGIN(TCM) + LENGTH(TCM);
    /* The X.509 verifier owns a 4480-byte frame and calls BearSSL's P-384
     * verification path below it.  Keep a conservative 16 KiB call-chain
     * budget; the linked image still leaves more than half the TCM free. */
    __stack_bottom = __stack_top - 16K;

    /DISCARD/ : {
        *(.comment*)
        *(.note*)
        *(.eh_frame*)
        *(.riscv.attributes)
    }
}

ASSERT(__image_end <= __stack_bottom,
       "Stage 1 image overlaps its 16 KiB stack")
