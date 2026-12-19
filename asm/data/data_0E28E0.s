	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .incbin "cvaos_us_baserom.gba", 0xE28E0, 0x90

    .global sSpriteSheetDefault1
sSpriteSheetDefault1: @ 0x080E2970
    .incbin "cvaos_us_baserom.gba", 0xE2970, 0x10

    .global sSpriteSheetDefault2
sSpriteSheetDefault2: @ 0x080E2980
    .incbin "cvaos_us_baserom.gba", 0xE2980, 0x10

    .global sSpriteSheetDefault4
sSpriteSheetDefault4: @ 0x080E2990
    .incbin "cvaos_us_baserom.gba", 0xE2990, 0x10

