	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sMinotaurAxeFrames
sMinotaurAxeFrames: @ 0x085286C8
    .incbin "cvaos_us_baserom.gba", 0x5286C8, 0x30
