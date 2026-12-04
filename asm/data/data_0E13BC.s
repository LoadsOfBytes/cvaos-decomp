	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    @ palette after sStatusEffectApplications, no known reader

    .global sSkillGraphicsSets
sSkillGraphicsSets: @ 0x080E13BC
    .incbin "cvaos_us_baserom.gba", 0xE13BC, 0x1DC
