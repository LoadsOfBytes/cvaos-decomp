	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sEventSceneEndingOrbitPoints
sEventSceneEndingOrbitPoints: @ 0x08118B4C
    .incbin "cvaos_us_baserom.gba", 0x118B4C, 0xA0
