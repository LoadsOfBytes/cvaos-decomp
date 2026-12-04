	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sDeathGfx
sDeathGfx: @ 0x08119498
    .incbin "cvaos_us_baserom.gba", 0x119498, 0x28
