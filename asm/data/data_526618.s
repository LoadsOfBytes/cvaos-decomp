	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sGardenAnimatedPropPaletteAnim
sGardenAnimatedPropPaletteAnim: @ 0x08526618
    .incbin "cvaos_us_baserom.gba", 0x526618, 0x18
