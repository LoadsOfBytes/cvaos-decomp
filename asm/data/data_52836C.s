	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sKyomaDemonHitAnimScript
sKyomaDemonHitAnimScript: @ 0x0852836C
    .incbin "cvaos_us_baserom.gba", 0x52836C, 0x8

    .global sChaos2PaletteSequence0
sChaos2PaletteSequence0: @ 0x08528374
    .incbin "cvaos_us_baserom.gba", 0x528374, 0xD

    .global sChaos2PaletteSequence1
sChaos2PaletteSequence1: @ 0x08528381
    .incbin "cvaos_us_baserom.gba", 0x528381, 0xD

    .global sChaos2PaletteSequence2
sChaos2PaletteSequence2: @ 0x0852838E
    .incbin "cvaos_us_baserom.gba", 0x52838E, 0xD

    .global sChaos2PaletteSequence3
sChaos2PaletteSequence3: @ 0x0852839B
    .incbin "cvaos_us_baserom.gba", 0x52839B, 0x1D

    .global sChaos2SparkAnimScript
sChaos2SparkAnimScript: @ 0x085283B8
    .incbin "cvaos_us_baserom.gba", 0x5283B8, 0x44

    .global sTsuchinokoHitAnimScript
sTsuchinokoHitAnimScript: @ 0x085283FC
    .incbin "cvaos_us_baserom.gba", 0x5283FC, 0x8

    .global sSkyFishFlyAnimScript
sSkyFishFlyAnimScript: @ 0x08528404
    .incbin "cvaos_us_baserom.gba", 0x528404, 0x8

    .global sSkyFishHitAnimScript
sSkyFishHitAnimScript: @ 0x0852840C
    .incbin "cvaos_us_baserom.gba", 0x52840C, 0x40

    .global sBigGolemPartPoses
sBigGolemPartPoses: @ 0x0852844C
    .incbin "cvaos_us_baserom.gba", 0x52844C, 0x140

    .global sBigGolemPartAngles
sBigGolemPartAngles: @ 0x0852858C
    .incbin "cvaos_us_baserom.gba", 0x52858C, 0x78
