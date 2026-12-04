	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sKillerDollPartOffsets
sKillerDollPartOffsets: @ 0x08528AC4
    .incbin "cvaos_us_baserom.gba", 0x528AC4, 0x20

    .global sLightningDollPartOffsets
sLightningDollPartOffsets: @ 0x08528AE4
    .incbin "cvaos_us_baserom.gba", 0x528AE4, 0x20

    .global sBeamSkeletonWalkProfile
sBeamSkeletonWalkProfile: @ 0x08528B04
    .incbin "cvaos_us_baserom.gba", 0x528B04, 0x13

    .global sBeamSkeletonDeathPieceOffsets
sBeamSkeletonDeathPieceOffsets: @ 0x08528B17
    .incbin "cvaos_us_baserom.gba", 0x528B17, 0x528B44 - 0x528B17
