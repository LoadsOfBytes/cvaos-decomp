	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sFragmentSpecs
sFragmentSpecs: @ 0x08528D3C
    .incbin "cvaos_us_baserom.gba", 0x528D3C, 0x20
