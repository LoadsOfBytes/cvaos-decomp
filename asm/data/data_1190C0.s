	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sLegionGfx
sLegionGfx: @ 0x081190C0
    .incbin "cvaos_us_baserom.gba", 0x1190C0, 0xC
