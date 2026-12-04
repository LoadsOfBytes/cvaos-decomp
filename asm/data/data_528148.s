	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sStolasPartPoses
sStolasPartPoses: @ 0x08528148
    .incbin "cvaos_us_baserom.gba", 0x528148, 0x60

    .global sStolasPartAngles
sStolasPartAngles: @ 0x085281A8
    .incbin "cvaos_us_baserom.gba", 0x5281A8, 0x20
