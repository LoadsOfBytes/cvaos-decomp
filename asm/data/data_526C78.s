	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data


    .global sTextWindowGfx
sTextWindowGfx: @ 0x08526C78
    .incbin "cvaos_us_baserom.gba", 0x526C78, 0x6C
