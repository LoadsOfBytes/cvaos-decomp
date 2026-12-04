	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .incbin "cvaos_us_baserom.gba", 0xE117C, 0x48

    .global sSomaSpriteSheet
sSomaSpriteSheet: @ 0x080E11C4
    .incbin "cvaos_us_baserom.gba", 0xE11C4, 0x10

    .global sSomaGfx
sSomaGfx: @ 0x080E11D4
    .incbin "cvaos_us_baserom.gba", 0xE11D4, 0x98

    .global sSomaAnimPalettes
sSomaAnimPalettes: @ 0x080E126C
    .incbin "cvaos_us_baserom.gba", 0xE126C, 0x5C

    .global sJuliusFrameList
sJuliusFrameList: @ 0x080E12C8
    .incbin "cvaos_us_baserom.gba", 0x0E12C8, 0x0E12DC - 0x0E12C8
