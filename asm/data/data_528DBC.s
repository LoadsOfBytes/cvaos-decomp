	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .data

    .global sRecoveryPickupParticleAnimScript
sRecoveryPickupParticleAnimScript: @ 0x08528DBC
    .incbin "cvaos_us_baserom.gba", 0x528DBC, 0x6391C0 - 0x528DBC

    .global sDebugTestEnemyAnimScripts
sDebugTestEnemyAnimScripts: @ 0x086391C0
    .incbin "cvaos_us_baserom.gba", 0x6391C0, 0x650A1C - 0x6391C0
