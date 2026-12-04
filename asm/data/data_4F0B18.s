	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sSomaDashFormAnims
sSomaDashFormAnims: @ 0x084F10A0
    .incbin "cvaos_us_baserom.gba", 0x4F10A0, 0xC

    .global sPlayerInitFuncs
sPlayerInitFuncs: @ 0x084F10AC
    .incbin "cvaos_us_baserom.gba", 0x4F10AC, 0x8
