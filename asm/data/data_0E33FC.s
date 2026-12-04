	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sObjSizeExtentsArm
sObjSizeExtentsArm: @ 0x080E33FC
    .incbin "cvaos_us_baserom.gba", 0xE33FC, 0x68
