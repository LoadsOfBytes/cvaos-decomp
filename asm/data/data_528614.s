	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sSkullArcherPatterns
sSkullArcherPatterns: @ 0x08528614
    .incbin "cvaos_us_baserom.gba", 0x528614, 0xC
