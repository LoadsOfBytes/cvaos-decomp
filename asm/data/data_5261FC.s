	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sTriggerZoneTriggerLists
sTriggerZoneTriggerLists: @ 0x085261FC
    .incbin "cvaos_us_baserom.gba", 0x5261FC, 0xC

    .global sTriggerZoneTriggerFuncs
sTriggerZoneTriggerFuncs: @ 0x08526208
    .incbin "cvaos_us_baserom.gba", 0x526208, 0xC

    .global sBreakablePropGraphics
sBreakablePropGraphics: @ 0x08526214
    .incbin "cvaos_us_baserom.gba", 0x526214, 0xA8
