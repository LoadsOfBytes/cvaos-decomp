	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sHeadStackDebrisGraphics
sHeadStackDebrisGraphics: @ 0x081193DC
    .incbin "cvaos_us_baserom.gba", 0x1193DC, 0x20

    .global sBaloreGfx
sBaloreGfx: @ 0x081193FC
    .incbin "cvaos_us_baserom.gba", 0x1193FC, 0x10

    .global sBaloreGfx2
sBaloreGfx2: @ 0x0811940C
    .incbin "cvaos_us_baserom.gba", 0x11940C, 0x1C

    .global sBaloreIntroPieceOrbitSpeeds
sBaloreIntroPieceOrbitSpeeds: @ 0x08119428
    .incbin "cvaos_us_baserom.gba", 0x119428, 0x68
