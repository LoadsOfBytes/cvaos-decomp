	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sManticoreWalkAnimScript
sManticoreWalkAnimScript: @ 0x08526D2C
    .incbin "cvaos_us_baserom.gba", 0x526D2C, 0x34

    .global sGiantGhostPaletteAnim
sGiantGhostPaletteAnim: @ 0x08526D60
    .incbin "cvaos_us_baserom.gba", 0x526D60, 0x2E8

    .global sGolemPartPoses
sGolemPartPoses: @ 0x08527048
    .incbin "cvaos_us_baserom.gba", 0x527048, 0x30C

    .global sGolemPartAngles
sGolemPartAngles: @ 0x08527354
    .incbin "cvaos_us_baserom.gba", 0x527354, 0x84

    .global sHeadhunterAnimScript0
sHeadhunterAnimScript0: @ 0x085273D8
    .incbin "cvaos_us_baserom.gba", 0x5273D8, 0x8

    .global sHeadhunterAnimScript1
sHeadhunterAnimScript1: @ 0x085273E0
    .incbin "cvaos_us_baserom.gba", 0x5273E0, 0x10

    .global sHeadhunterAnimScript2
sHeadhunterAnimScript2: @ 0x085273F0
    .incbin "cvaos_us_baserom.gba", 0x5273F0, 0x10
