	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sMapScreenBgPalette
sMapScreenBgPalette: @ 0x081183CC
    .incbin "cvaos_us_baserom.gba", 0x1183CC, 0x1183F4 - 0x1183CC

    .global sTextBgPalette
sTextBgPalette: @ 0x081183F4
    .incbin "cvaos_us_baserom.gba", 0x1183F4, 0x44

    .global sHudMapTiles
sHudMapTiles: @ 0x08118438
    .incbin "cvaos_us_baserom.gba", 0x118438, 0xC

    .global sHudMapPalettes
sHudMapPalettes: @ 0x08118444
    .incbin "cvaos_us_baserom.gba", 0x118444, 0xCC
