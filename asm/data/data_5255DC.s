	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sParallaxSpriteEntries
sParallaxSpriteEntries: @ 0x085255DC
    .incbin "cvaos_us_baserom.gba", 0x5255DC, 0x7C0

    .global sBgPaletteCycles
sBgPaletteCycles: @ 0x08525D9C
    .incbin "cvaos_us_baserom.gba", 0x525D9C, 0x220

    .global sWarpRoomEntries
sWarpRoomEntries: @ 0x08525FBC
    .incbin "cvaos_us_baserom.gba", 0x525FBC, 0x48

    .global sBreakableBlockGraphics
sBreakableBlockGraphics: @ 0x08526004
    .incbin "cvaos_us_baserom.gba", 0x526004, 0x60
