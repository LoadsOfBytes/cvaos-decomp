	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    @ two walk profiles, read as sRedSoulShotInfo + 0xC0 and + 0xD4

    .global sSkillCreakingSkullFrames
sSkillCreakingSkullFrames: @ 0x084F13DC
    .incbin "cvaos_us_baserom.gba", 0x4F13DC, 0x4F13E8 - 0x4F13DC

    .global sSkillCreakingSkullBiteFrames
sSkillCreakingSkullBiteFrames: @ 0x084F13E8
    .incbin "cvaos_us_baserom.gba", 0x4F13E8, 0x4F140C - 0x4F13E8
