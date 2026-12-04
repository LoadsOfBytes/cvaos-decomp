	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sManEaterHeadOrbitPoints
sManEaterHeadOrbitPoints: @ 0x0852889C
    .incbin "cvaos_us_baserom.gba", 0x52889C, 0xC
