	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    @ two walk profiles, read as sRedSoulShotInfo + 0xC0 and + 0xD4

    .incbin "cvaos_us_baserom.gba", 0x4F1388, 0x1E

    .global sSkillSirenNotes
sSkillSirenNotes: @ 0x084F13A6
    .incbin "cvaos_us_baserom.gba", 0x4F13A6, 0x4F13AA - 0x4F13A6

    .global sSkillUneWalkProfile
sSkillUneWalkProfile: @ 0x084F13AA
    .incbin "cvaos_us_baserom.gba", 0x4F13AA, 0x4F13B4 - 0x4F13AA
