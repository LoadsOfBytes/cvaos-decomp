	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sNemesisTurn
sNemesisTurn: @ 0x081194D0
    .incbin "cvaos_us_baserom.gba", 0x1194D0, 0xC

    .global sBuerPositions
sBuerPositions: @ 0x081194DC
    .incbin "cvaos_us_baserom.gba", 0x1194DC, 0x24
