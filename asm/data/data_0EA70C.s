	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .align 2, 0

    .incbin "cvaos_us_baserom.gba", 0x0EA70C, 0x116650 - 0x0EA70C
