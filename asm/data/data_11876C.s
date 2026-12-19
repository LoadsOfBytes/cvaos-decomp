	.include "asm/gba_constants.inc"
    .include "asm/macros.inc"

	.syntax unified

    .section .rodata

@ Two unused copies of an assert file name ("../graph/dr_objhit.h", "obj_").
    .global sObjectTableUnusedAssertText0
sObjectTableUnusedAssertText0: @ 0x0811876C
    .incbin "cvaos_us_baserom.gba", 0x11876C, 0x20

    .global sObjectTableUnusedAssertText1
sObjectTableUnusedAssertText1: @ 0x0811878C
    .incbin "cvaos_us_baserom.gba", 0x11878C, 0x20
