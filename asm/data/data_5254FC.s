	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sMenuCursorPalette
sMenuCursorPalette: @ 0x085254FC
    .incbin "cvaos_us_baserom.gba", 0x5254FC, 0x8
