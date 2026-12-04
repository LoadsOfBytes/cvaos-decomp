	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sEventSceneEndingCenterEffectOffsets
sEventSceneEndingCenterEffectOffsets: @ 0x08118BF4
    .incbin "cvaos_us_baserom.gba", 0x118BF4, 0x91

    .global sEventSceneMinaTalkTalkTable
sEventSceneMinaTalkTalkTable: @ 0x08118C85
    .incbin "cvaos_us_baserom.gba", 0x118C85, 0x5B
