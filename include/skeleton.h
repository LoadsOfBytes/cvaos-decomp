#ifndef SKELETON_H
#define SKELETON_H

/* Functions of enemy/skeleton.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void Skeleton_UpdatePatrol(struct Entity *entity);
extern void Skeleton_UpdateCombatMovement(struct Entity *entity);
extern void Skeleton_UpdateIdle(struct Entity *entity);
extern void Skeleton_UpdateAttackPreparation(struct Entity *entity);
extern void Skeleton_UpdateThrow(struct Entity *entity);
extern void Skeleton_UpdateDeath(struct Entity *entity);
extern void SkeletonLinkedPart_Update(struct Entity *entity);
extern void SkeletonAttachedPart_Update(struct Entity *entity);
extern void Skeleton_UpdateBestiaryPreview(struct Entity *entity);
extern struct Entity *Entity_CreateLinkedAndHide(struct Entity *entity, EntityFunc updateFunc);
extern void Skeleton_OnHit(struct Entity *entity, s32 attacker, u16 *hit);

#endif /* SKELETON_H */
