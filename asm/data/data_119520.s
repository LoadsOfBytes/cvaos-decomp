	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sBelmontGfx
sBelmontGfx: @ 0x08119520
    .incbin "cvaos_us_baserom.gba", 0x119520, 0x14
