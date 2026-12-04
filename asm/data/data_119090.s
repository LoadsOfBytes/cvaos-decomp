	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sMimicAnimation
sMimicAnimation: @ 0x08119090
    .incbin "cvaos_us_baserom.gba", 0x119090, 0x8
