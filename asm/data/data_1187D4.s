	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .align 2, 0

    .global sEventScenePrologueBattleSpotsB
sEventScenePrologueBattleSpotsB: @ 0x081187D4
    .incbin "cvaos_us_baserom.gba", 0x1187D4, 0x1188E4 - 0x1187D4
