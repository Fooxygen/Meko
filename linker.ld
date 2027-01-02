
/*  Meko
    Copyright (c) 2027 Fooxygen.
    Licensed under the MIT License. */

OUTPUT_ARCH(riscv)
ENTRY(_start)

MEMORY {
    RAM (rwx) : ORIGIN = 0x80000000, LENGTH = 128M
}

SECTIONS {
    .text : {
        KEEP(*(.text.entry))
        *(.text .text.*)
    } > RAM

    .rodata : {
        *(.rodata .rodata.* .srodata .srodata.*)
    } > RAM

    .data : {
        *(.data .data.* .sdata .sdata.*)
    } > RAM

    .bss (NOLOAD) : {
        __bss_begin = .;
        *(.bss .bss.* .sbss .sbss.*)
        __bss_end = .;
    } > RAM

    __ram_begin    = ORIGIN(RAM);
    __ram_end      = ORIGIN(RAM) + LENGTH(RAM);
    __stack_bottom = ORIGIN(RAM) + LENGTH(RAM);
}
