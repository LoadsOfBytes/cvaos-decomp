	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    @ 12 bytes after sBlueSoulInfo, no known reader

    .global sBlueSoulForms
sBlueSoulForms: @ 0x080E1A74
    .incbin "cvaos_us_baserom.gba", 0x0E1A74, 0x0E1AA8 - 0x0E1A74

    .global sSkillCreakingSkullAngles
sSkillCreakingSkullAngles: @ 0x080E1AA8
    .incbin "cvaos_us_baserom.gba", 0x0E1AA8, 0x0E1AF8 - 0x0E1AA8
