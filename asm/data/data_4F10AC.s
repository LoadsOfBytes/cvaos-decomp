	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sPlayerInitFuncs
sPlayerInitFuncs: @ 0x084F10AC
    .incbin "cvaos_us_baserom.gba", 0x4F10AC, 0x8
