	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sPlayerStatusIconPalettes
sPlayerStatusIconPalettes: @ 0x084F10BC
    .incbin "cvaos_us_baserom.gba", 0x4F10BC, 0x4

    .global sWeaponGfxTable
sWeaponGfxTable: @ 0x084F10C0
    .incbin "cvaos_us_baserom.gba", 0x4F10C0, 0xBC

    .global sWeaponSpriteSheetTable
sWeaponSpriteSheetTable: @ 0x084F117C
    .incbin "cvaos_us_baserom.gba", 0x4F117C, 0xBC

    .global sWeaponAttackAnims
sWeaponAttackAnims: @ 0x084F1238
    .incbin "cvaos_us_baserom.gba", 0x4F1238, 0x14
