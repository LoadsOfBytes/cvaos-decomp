#ifndef HIT_REACTIONS_CONSTANTS_H
#define HIT_REACTIONS_CONSTANTS_H

/*
 * How the player reacts to a hit: PlayerContactDamage.reaction, copied to
 * playerState.hitReaction. The player updates choose the state from it.
 */
#define HIT_REACTION_FLINCH    0 /* on the ground stagger in place, in the air as KNOCKBACK;
                                    becomes KNOCKBACK when the hit takes over a quarter of max HP */
#define HIT_REACTION_KNOCKBACK 1 /* thrown back away from the source of the hit */
#define HIT_REACTION_NONE      2 /* only the damage, the player is not interrupted */
#define HIT_REACTION_LAUNCH    3 /* thrown with the velocity from Player_SetKnockbackVelocity */

#endif /* HIT_REACTIONS_CONSTANTS_H */
