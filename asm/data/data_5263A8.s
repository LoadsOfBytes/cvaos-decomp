	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sRoomDecorationVariants
sRoomDecorationVariants: @ 0x085263A8
    .incbin "cvaos_us_baserom.gba", 0x5263A8, 0x60

    .global sRollerVariantFuncs
sRollerVariantFuncs: @ 0x08526408
    .incbin "cvaos_us_baserom.gba", 0x526408, 0xC

    .global sChaoticRealmVortexPaletteAnim
sChaoticRealmVortexPaletteAnim: @ 0x08526414
    .incbin "cvaos_us_baserom.gba", 0x526414, 0x34

    .global sChaoticRealmVortexEffectAnimScriptVariant0
sChaoticRealmVortexEffectAnimScriptVariant0: @ 0x08526448
    .incbin "cvaos_us_baserom.gba", 0x526448, 0x14

    .global sChaoticRealmVortexEffectAnimScript
sChaoticRealmVortexEffectAnimScript: @ 0x0852645C
    .incbin "cvaos_us_baserom.gba", 0x52645C, 0x10

    .global sSpinningBladeSteps
sSpinningBladeSteps: @ 0x0852646C
    .incbin "cvaos_us_baserom.gba", 0x52646C, 0x30
