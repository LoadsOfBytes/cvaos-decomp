	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sLegionPaletteAnim0
sLegionPaletteAnim0: @ 0x085282D0
    .incbin "cvaos_us_baserom.gba", 0x5282D0, 0x24

    .global sLegionPaletteAnim1
sLegionPaletteAnim1: @ 0x085282F4
    .incbin "cvaos_us_baserom.gba", 0x5282F4, 0x34

    .global sLegionAnimScript3
sLegionAnimScript3: @ 0x08528328
    .incbin "cvaos_us_baserom.gba", 0x528328, 0x8

    .global sLegionDestructibleFragmentAnimScript
sLegionDestructibleFragmentAnimScript: @ 0x08528330
    .incbin "cvaos_us_baserom.gba", 0x528330, 0x10
