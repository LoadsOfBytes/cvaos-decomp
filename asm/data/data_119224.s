	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sChaos2Gfx
sChaos2Gfx: @ 0x08119224
    .incbin "cvaos_us_baserom.gba", 0x119224, 0xC

