	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .align 2, 0

    .global sTriggerZoneSolidCallbacks
sTriggerZoneSolidCallbacks: @ 0x08118520
    .incbin "cvaos_us_baserom.gba", 0x118520, 0x1C
