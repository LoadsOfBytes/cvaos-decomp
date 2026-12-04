	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    @ palette after sStatusEffectApplications, no known reader

    .incbin "cvaos_us_baserom.gba", 0xE1344, 0x74
