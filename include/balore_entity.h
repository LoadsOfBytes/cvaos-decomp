#ifndef BALORE_ENTITY_H
#define BALORE_ENTITY_H

/*
 * Balore keeps its work slots in ext.balore (body), ext.balorePart,
 * ext.baloreHitBox, ext.baloreHand, ext.baloreEffect, ext.balorePiece,
 * ext.baloreOverlay and ext.baloreEmitter. Views that do not fit a member:
 * - hands: bytes 0 / 1 of the entity field enemyStatus - animation their hit
 *   boxes follow, and hit flags copied to the hit boxes (1 = strong hit 90 /
 *   HIT_REACTION_LAUNCH, 2 = 80, else 55; 4 = solid for the player). Byte views, so
 *   the macros keep the original cast form;
 * - emitter (BaloreEmitter_Draw): 16.16 y step between its 8 drawn copies
 *   (outside the work area; the x step is ext.baloreEmitter.stepX).
 * The macros expand to member chains or to the ENTITY_* views of the common
 * block (structs/ewram.h) without added parentheses; use them with a plain
 * base expression.
 */
#define BALORE_HAND_ANIM(e) ((e)->enemyStatus.bytes[0])
#define BALORE_HAND_HIT_FLAGS(e) ((e)->enemyStatus.bytes[1])
#define BALORE_EMITTER_STEP_Y(e) ENTITY_WORD_510(e)

#endif /* BALORE_ENTITY_H */
