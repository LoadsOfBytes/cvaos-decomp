	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sTextEntries
sTextEntries: @ 0x08506B38
    .incbin "cvaos_us_baserom.gba", 0x506B38, 0x2D3C

    .incbin "cvaos_us_baserom.gba", 0x509874, 0x2

    .global sText8Font
sText8Font: @ 0x08509876
    .incbin "cvaos_us_baserom.gba", 0x509876, 0x8C0

    .global sText12Font
sText12Font: @ 0x0850A136
    .incbin "cvaos_us_baserom.gba", 0x50A136, 0x4832
