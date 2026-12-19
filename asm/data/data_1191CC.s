	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sChaosGfx
sChaosGfx: @ 0x081191CC
    .incbin "cvaos_us_baserom.gba", 0x1191CC, 0x14

