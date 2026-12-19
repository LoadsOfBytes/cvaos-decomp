	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sUnusedSolidColorPalettes
sUnusedSolidColorPalettes: @ 0x080E2A04
    .incbin "cvaos_us_baserom.gba", 0xE2A04, 0x100

