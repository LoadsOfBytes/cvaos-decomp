	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

@ Graphics resource list of the Julius entity: four frames.
    .global sJuliusEntityGfx
sJuliusEntityGfx: @ 0x081186C8
    .incbin "cvaos_us_baserom.gba", 0x1186C8, 0x14
