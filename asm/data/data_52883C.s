	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sSkullMillioneFamilyVariants
sSkullMillioneFamilyVariants: @ 0x0852883C
    .incbin "cvaos_us_baserom.gba", 0x52883C, 0x3C
