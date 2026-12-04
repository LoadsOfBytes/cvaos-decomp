	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sShopBgMaps
sShopBgMaps: @ 0x08526640
    .incbin "cvaos_us_baserom.gba", 0x526640, 0x18

    .global sEventSceneCreateFuncs
sEventSceneCreateFuncs: @ 0x08526658
    .incbin "cvaos_us_baserom.gba", 0x526658, 0x80

    .global sEventSceneUpdateFuncs
sEventSceneUpdateFuncs: @ 0x085266D8
    .incbin "cvaos_us_baserom.gba", 0x5266D8, 0x80
