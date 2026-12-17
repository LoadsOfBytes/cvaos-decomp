#ifndef GRAHAM_PROJECTILE_H
#define GRAHAM_PROJECTILE_H

/*
 * Graham's projectiles keep their work slots in ext.grahamShot,
 * ext.grahamSpiral and ext.grahamSpread. Views that do not fit a member:
 * - spiral spin: the spin added to the ring angle per frame (outside the
 *   work area).
 * The macros expand to member chains or to the ENTITY_* views of the common
 * block (structs/ewram.h) without added parentheses; use them with a plain
 * base expression.
 */
#define GRAHAM_SPIRAL_SPIN(e) ENTITY_WORD_510(e)

#endif /* GRAHAM_PROJECTILE_H */
