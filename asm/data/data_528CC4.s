	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sMandragoraDeathParts
sMandragoraDeathParts: @ 0x08528CC4
    .incbin "cvaos_us_baserom.gba", 0x528CC4, 0x44
