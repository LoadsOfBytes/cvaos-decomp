	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .align 2, 0

    .global sRotatingPlatformShapes
sRotatingPlatformShapes: @ 0x081186A4
    .incbin "cvaos_us_baserom.gba", 0x1186A4, 0x38

    .global sObjectTableGraphics
sObjectTableGraphics: @ 0x081186DC
    .incbin "cvaos_us_baserom.gba", 0x1186DC, 0xD0
