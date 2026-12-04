	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sUnk_081191AC
sUnk_081191AC: @ 0x081191AC
    .incbin "cvaos_us_baserom.gba", 0x1191AC, 0x20

    .global sChaosGfx
sChaosGfx: @ 0x081191CC
    .incbin "cvaos_us_baserom.gba", 0x1191CC, 0x14
