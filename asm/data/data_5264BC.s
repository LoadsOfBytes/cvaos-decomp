	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sInputChallengePlatformLevelPatterns
sInputChallengePlatformLevelPatterns: @ 0x085264BC
    .incbin "cvaos_us_baserom.gba", 0x5264BC, 0x14

    .global sVerticalPlatformVariants
sVerticalPlatformVariants: @ 0x085264D0
    .incbin "cvaos_us_baserom.gba", 0x5264D0, 0x40

    .global sHorizontalPlatformVariants
sHorizontalPlatformVariants: @ 0x08526510
    .incbin "cvaos_us_baserom.gba", 0x526510, 0x40
