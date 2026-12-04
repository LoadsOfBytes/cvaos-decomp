	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sChaosMarkOffsets
sChaosMarkOffsets: @ 0x081191EC
    .incbin "cvaos_us_baserom.gba", 0x1191EC, 0x38

    .global sChaos2Gfx
sChaos2Gfx: @ 0x08119224
    .incbin "cvaos_us_baserom.gba", 0x119224, 0xC
