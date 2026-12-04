	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    @ 12 bytes after sBlueSoulInfo, no known reader

    .incbin "cvaos_us_baserom.gba", 0xE1A58, 0xC
