	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sLegionShotFrames
sLegionShotFrames: @ 0x081190E4
    .incbin "cvaos_us_baserom.gba", 0x1190E4, 0x60
