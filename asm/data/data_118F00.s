	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sHeadhunterGfx
sHeadhunterGfx: @ 0x08118F00
    .incbin "cvaos_us_baserom.gba", 0x118F00, 0x14
