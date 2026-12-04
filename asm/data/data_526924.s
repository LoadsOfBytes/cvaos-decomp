	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sEventSceneEndingPaletteTransitions
sEventSceneEndingPaletteTransitions: @ 0x08526924
    .incbin "cvaos_us_baserom.gba", 0x526924, 0xB8

    .global sConversationTextTable
sConversationTextTable: @ 0x085269DC
    .incbin "cvaos_us_baserom.gba", 0x5269DC, 0x20
