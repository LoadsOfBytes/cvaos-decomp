	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sParticleAnimEntries
sParticleAnimEntries: @ 0x085251A8
    .incbin "cvaos_us_baserom.gba", 0x5251A8, 0x4C

    .global sPlayerFlashInfo
sPlayerFlashInfo: @ 0x085251F4
    .incbin "cvaos_us_baserom.gba", 0x5251F4, 0x2A4

    .global sParticleTemplateLists
sParticleTemplateLists: @ 0x08525498
    .incbin "cvaos_us_baserom.gba", 0x525498, 0x8

    .global sPauseMenuBgMaps
sPauseMenuBgMaps: @ 0x085254A0
    .incbin "cvaos_us_baserom.gba", 0x5254A0, 0x20

    .global sPauseMenuPageOpenFuncs
sPauseMenuPageOpenFuncs: @ 0x085254C0
    .incbin "cvaos_us_baserom.gba", 0x5254C0, 0x1C

    .global sPauseMenuPageUpdateFuncs
sPauseMenuPageUpdateFuncs: @ 0x085254DC
    .incbin "cvaos_us_baserom.gba", 0x5254DC, 0x1C
