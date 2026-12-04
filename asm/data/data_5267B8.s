	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sEventSceneJuliusKeepsPromisePaletteSteps
sEventSceneJuliusKeepsPromisePaletteSteps: @ 0x085267B8
    .incbin "cvaos_us_baserom.gba", 0x5267B8, 0x20
