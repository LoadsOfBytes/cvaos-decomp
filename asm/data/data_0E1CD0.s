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

    .global sObjSizeExtents
sObjSizeExtents: @ 0x080E29A0
    .incbin "cvaos_us_baserom.gba", 0xE29A0, 0x164

    .global sObjTileGrid4bpp
sObjTileGrid4bpp: @ 0x080E2B04
    .incbin "cvaos_us_baserom.gba", 0xE2B04, 0x20

    .global sObjTileGrid8bpp
sObjTileGrid8bpp: @ 0x080E2B24
    .incbin "cvaos_us_baserom.gba", 0xE2B24, 0x10
