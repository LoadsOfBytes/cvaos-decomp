	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .incbin "cvaos_us_baserom.gba", 0x528DD0, 0x1103F0

    .global sDebugTestEnemyAnimScripts
sDebugTestEnemyAnimScripts: @ 0x086391C0
    .incbin "cvaos_us_baserom.gba", 0x6391C0, 0x1785C

