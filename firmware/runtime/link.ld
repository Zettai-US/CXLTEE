ENTRY(_start)

MEMORY {
    RUNTIME (rx) : ORIGIN = 0x80040000, LENGTH = 256K
    WORKSPACE (rw) : ORIGIN = 0x80080000, LENGTH = 64K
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
    } > RUNTIME :text

    __runtime_text_end = .;
    __workspace_start = ORIGIN(WORKSPACE);
    __workspace_end = ORIGIN(WORKSPACE) + LENGTH(WORKSPACE);
    __handoff_start = ORIGIN(WORKSPACE);
    __handoff_end = __handoff_start + 256;

    /* VMA is private RW/NX workspace; LMA remains contiguous in the signed
     * flat Runtime image and is copied by start.S. */
    .data __handoff_end : AT(ALIGN(__runtime_text_end, 8)) {
        __data_start = .;
        *(.sdata*)
        *(.data*)
        *(.got)
        *(.got.*)
        . = ALIGN(8);
        __data_end = .;
    } > WORKSPACE :data
    __data_load_start = LOADADDR(.data);

    .bss (NOLOAD) : ALIGN(8) {
        __bss_start = .;
        *(.sbss*)
        *(.bss*)
        *(COMMON)
        . = ALIGN(8);
        __bss_end = .;
    } > WORKSPACE :data

    __runtime_image_end = LOADADDR(.data) + SIZEOF(.data);
    __stack_top = ORIGIN(WORKSPACE) + LENGTH(WORKSPACE);
    __stack_bottom = __stack_top - 16K;

    /DISCARD/ : {
        *(.comment*)
        *(.note*)
        *(.eh_frame*)
        *(.riscv.attributes)
    }
}

ASSERT(__runtime_image_end <= ORIGIN(RUNTIME) + LENGTH(RUNTIME),
       "signed Runtime image exceeds private RX memory")
ASSERT(__bss_end <= __stack_bottom,
       "Runtime workspace overlaps its 16 KiB stack")
ASSERT(__data_start >= __handoff_end,
       "Runtime mutable data overlaps the Stage-1 handoff")
ASSERT(__handoff_start >= __workspace_start &&
       __handoff_end <= __workspace_end,
       "Runtime handoff escapes the scrubbed workspace")
ASSERT(__data_start >= __workspace_start && __bss_end <= __stack_bottom,
       "Runtime writable state escapes the scrubbed workspace")
ASSERT(__stack_bottom >= __workspace_start && __stack_top == __workspace_end,
       "Runtime stack escapes the scrubbed workspace")
