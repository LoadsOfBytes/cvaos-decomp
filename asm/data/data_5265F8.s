	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sLegionWalkingCorpsePoints
sLegionWalkingCorpsePoints: @ 0x085265F8
    .incbin "cvaos_us_baserom.gba", 0x5265F8, 0x10
