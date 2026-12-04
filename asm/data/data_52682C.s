	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sEventSceneMeetGrahamAnimList
sEventSceneMeetGrahamAnimList: @ 0x0852682C
    .incbin "cvaos_us_baserom.gba", 0x52682C, 0x7C

    .global sEventSceneEndingParticleFrames
sEventSceneEndingParticleFrames: @ 0x085268A8
    .incbin "cvaos_us_baserom.gba", 0x5268A8, 0x10
