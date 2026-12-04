	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sGrahamFirstFormGfx
sGrahamFirstFormGfx: @ 0x0811954C
    .incbin "cvaos_us_baserom.gba", 0x11954C, 0xC
