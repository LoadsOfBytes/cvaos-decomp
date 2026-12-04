	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .global sAnimViewerInitialFrame
sAnimViewerInitialFrame: @ 0x08118D24
    .incbin "cvaos_us_baserom.gba", 0x118D24, 0x9C

    .global sAssertFileLtInline
sAssertFileLtInline: @ 0x08118DC0
    .incbin "cvaos_us_baserom.gba", 0x118DC0, 0x14

    .global sAssertExprOpdId
sAssertExprOpdId: @ 0x08118DD4
    .incbin "cvaos_us_baserom.gba", 0x118DD4, 0x88
