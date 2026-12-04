	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .align 2, 0

    .incbin "cvaos_us_baserom.gba", 0x0EA70C, 0x116650 - 0x0EA70C

    .global sMapCellRoomInfo
sMapCellRoomInfo: @ 0x08116650
    .incbin "cvaos_us_baserom.gba", 0x116650, 0x1 @ TODO: size

    .incbin "cvaos_us_baserom.gba", 0x116651, 0x117DD0 - 0x116651

    .global sMapCellEdges
sMapCellEdges: @ 0x08117DD0
    .incbin "cvaos_us_baserom.gba", 0x117DD0, 0x1 @ TODO: size

    .incbin "cvaos_us_baserom.gba", 0x117DD1, 0x1183B0 - 0x117DD1

    .global sGameFlagMapCoordinates
sGameFlagMapCoordinates: @ 0x081183B0
    .incbin "cvaos_us_baserom.gba", 0x1183B0, 0x1

    .incbin "cvaos_us_baserom.gba", 0x1183B1, 0x1183CC - 0x1183B1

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
