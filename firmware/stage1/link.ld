ENTRY(_start)

MEMORY {
    IMMUTABLE (rx) : ORIGIN = 0x80001000, LENGTH = 40K
    MUTABLE (rw) : ORIGIN = 0x8000b000, LENGTH = 88K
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
    } > IMMUTABLE :text

    __stage1_text_end = .;

    .data ORIGIN(MUTABLE) : AT(ALIGN(__stage1_text_end, 8)) {
        __data_start = .;
        *(.sdata*)
        *(.data*)
        /* BearSSL's resolved vtable references use a static GOT.  Fold it
         * into the non-executable data segment; the ELF policy separately
         * requires that no dynamic relocations remain. */
        *(.got)
        *(.got.*)
        . = ALIGN(8);
        __data_end = .;
    } > MUTABLE :data
    __data_load_start = LOADADDR(.data);
    __data_load_end = LOADADDR(.data) + SIZEOF(.data);

    .bss (NOLOAD) : ALIGN(8) {
        __bss_start = .;
        *(.sbss*)
        *(.bss*)
        *(COMMON)
        . = ALIGN(8);
        __bss_end = .;
    } > MUTABLE :data

    __image_end = __data_load_end;
    __stage1_mutable_end = .;
    __stack_top = ORIGIN(MUTABLE) + LENGTH(MUTABLE);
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
ASSERT(__data_load_start >= ORIGIN(IMMUTABLE),
       "Stage 1 data load image starts below immutable TCM")
ASSERT(__data_load_end <= ORIGIN(MUTABLE),
       "Stage 1 retained image exceeds immutable TCM")
ASSERT(__stage1_mutable_end <= __stack_bottom,
       "Stage 1 mutable state overlaps its 16 KiB stack")
