	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

    .align 2, 0

    .global sWarpLightPaletteSteps
sWarpLightPaletteSteps: @ 0x081185F8
    .incbin "cvaos_us_baserom.gba", 0x1185F8, 0x38
