	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .incbin "cvaos_us_baserom.gba", 0x4F15A8, 0x14414

    .incbin "cvaos_us_baserom.gba", 0x5059BC, 0x180
