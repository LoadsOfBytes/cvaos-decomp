	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sButtonConfigChoiceSlots
sButtonConfigChoiceSlots: @ 0x08525510
    .incbin "cvaos_us_baserom.gba", 0x525510, 0xC

    .global sBestiaryAttributeIcons
sBestiaryAttributeIcons: @ 0x0852551C
    .incbin "cvaos_us_baserom.gba", 0x52551C, 0x48

    .global sGatePaletteAnim0
sGatePaletteAnim0: @ 0x08525564
    .incbin "cvaos_us_baserom.gba", 0x525564, 0x10

    .global sGatePaletteAnim1
sGatePaletteAnim1: @ 0x08525574
    .incbin "cvaos_us_baserom.gba", 0x525574, 0x28
