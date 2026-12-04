	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sBaloreEyeAnimOffsets
sBaloreEyeAnimOffsets: @ 0x085287C4
    .incbin "cvaos_us_baserom.gba", 0x5287C4, 0x9

    .global sBalorePartAnimOffsets
sBalorePartAnimOffsets: @ 0x085287CD
    .incbin "cvaos_us_baserom.gba", 0x5287CD, 0x9

    .global sBaloreIntroFlashPalettes
sBaloreIntroFlashPalettes: @ 0x085287D6
    .incbin "cvaos_us_baserom.gba", 0x5287D6, 0x6
