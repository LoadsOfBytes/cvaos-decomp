	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .align 2, 0

    .global sEventSceneJuliusBattleStartGfx
sEventSceneJuliusBattleStartGfx: @ 0x0811892C
    .incbin "cvaos_us_baserom.gba", 0x11892C, 0x74
