#ifndef WITCH_H
#define WITCH_H

/* Prototype aliases for enemy/witch.c. */

#include "types.h"
#include "structs/ewram.h"

/* The same function for callers that were compiled without a prototype
 * (implicit int): the arguments are not narrowed. */
extern void Witch_SpawnGroundProjectileWide(struct Entity *owner, s32 x, s32 y, s32 state) asm("Witch_SpawnGroundProjectile");

/* The same function declared with an s16 phase (the attack part sign-extends it). */
extern void Witch_SpawnOrbitParticlesSigned(struct Entity *entity, s16 phase) asm("Witch_SpawnOrbitParticles");

#endif /* WITCH_H */
