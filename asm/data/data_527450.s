	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sPeepingEyeAnimSets
sPeepingEyeAnimSets: @ 0x08527450
    .incbin "cvaos_us_baserom.gba", 0x527450, 0x33C

    .global sGreatArmorPartPoses
sGreatArmorPartPoses: @ 0x0852778C
    .incbin "cvaos_us_baserom.gba", 0x52778C, 0x3F0

    .global sGreatArmorPartAngles
sGreatArmorPartAngles: @ 0x08527B7C
    .incbin "cvaos_us_baserom.gba", 0x527B7C, 0xA0

    .global sDevilPartPoses
sDevilPartPoses: @ 0x08527C1C
    .incbin "cvaos_us_baserom.gba", 0x527C1C, 0xB4

    .global sDevilPartAngles
sDevilPartAngles: @ 0x08527CD0
    .incbin "cvaos_us_baserom.gba", 0x527CD0, 0x308

    .global sCreakingSkullPartPoses
sCreakingSkullPartPoses: @ 0x08527FD8
    .incbin "cvaos_us_baserom.gba", 0x527FD8, 0xD8

    .global sCreakingSkullPartAngles
sCreakingSkullPartAngles: @ 0x085280B0
    .incbin "cvaos_us_baserom.gba", 0x5280B0, 0x74
