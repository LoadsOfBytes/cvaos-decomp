	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sJuliusFrameList
sJuliusFrameList: @ 0x080E12C8
    .incbin "cvaos_us_baserom.gba", 0xE12C8, 0x14

