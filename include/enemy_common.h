#ifndef ENEMY_COMMON_H
#define ENEMY_COMMON_H

/* Functions of engine/enemy_common.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"
#include "entity_common.h"

extern s32 Entity_AdjustSpeedForSlope(struct Entity *entity, s32 speed);
extern s32 Enemy_IsStunned(struct Entity *entity);
extern s32 Enemy_IsStunnedNoFlash(struct Entity *entity);
extern void Enemy_UpdateFragmentDeath(struct Entity *entity);
extern void Entity_SnapToGround(struct Entity *entity);
extern void Enemy_ResetFromTemplate(struct Entity *entity);
extern s32 Entity_IsOutsideRoomMap(struct Entity *entity);
extern void Entity_UpdateBoxes(struct Entity *entity);
extern void HitEffect_Update(struct Entity *entity);
extern void Hit_GetContactPoint(struct Entity *a, struct Entity *b, s16 *outX, s16 *outY);
extern s32 Entity_IsFacingTarget(struct Entity *entity);
extern s16 Entity_GetTargetDistanceY(struct Entity *entity);
/* The same function for callers that were compiled without a prototype
 * (implicit int): the result is not narrowed. */
extern s32 Entity_GetTargetDistanceYWide(struct Entity *entity) asm("Entity_GetTargetDistanceY");
extern void Enemy_UpdateFragmentDeathWithSpread(struct Entity *entity, s32 interval, s32 width, s32 height);
extern void Heap_Free(void *allocation);
extern void *Heap_Alloc(u16 words);
extern void Room_ResetTransientState(void);
extern s32 Enemy_UpdateHitFlash(struct Entity *entity);
extern s16 Entity_GetTargetDistanceX(struct Entity *entity);
/* The same function for callers that were compiled without a prototype
 * (implicit int): the result is not narrowed. */
extern s32 Entity_GetTargetDistanceXWide(struct Entity *entity) asm("Entity_GetTargetDistanceX");
extern s32 Entity_ClampXToRoom(struct Entity *entity, s32 inset);
extern s32 Entity_GetTargetDirection(struct Entity *entity);
extern u8 Entity_IsTargetWithinRange(struct Entity *entity, u32 range);
extern u16 Entity_GetTargetAngleAbove16(struct Entity *entity);
extern s32 Entity_IsTargetInCenteredBox(struct Entity *entity, u16 width, u16 height);
extern s32 Collision_IsWalkBlocked(s32 x_, s32 y_);
extern s32 Entity_MoveWithBoxCollision(struct Entity *entity, s32 landingVelocity, s32 xOffset_, s32 yOffset_, s32 width_, s32 height_, s32 movement);
extern s32 Entity_MoveWithFilteredBoxCollision(struct Entity *entity, s32 landingVelocity, s32 xOffset_, s32 yOffset_, s32 width_, s32 height_, s32 movement);
extern s16 Hit_ResolveDamage(struct Entity *entity, struct Entity *other, u16 *hit, s16 inputDamage);
/* The same function for callers that were compiled without a prototype
 * (implicit int): result and arguments are not narrowed. */
extern s32 Hit_ResolveDamageWide(struct Entity *entity, struct Entity *other, u16 *hit, s32 inputDamage) asm("Hit_ResolveDamage");
extern void Entity_FaceTarget(struct Entity *entity);
/* The same function for a caller compiled without a prototype that passes
 * two extra (unused) arguments (DiscArmor_OnHit). */
extern void Entity_FaceTargetWide(struct Entity *entity, s32 attacker, u16 *hit) asm("Entity_FaceTarget");

/* Nonzero when the target is in front of entity and at most range away. */
static inline s32 Entity_IsTargetInFrontWithin(struct Entity *entity, s32 range)
{
    if ((entity->flipX && (s8)Entity_GetTargetDirection(entity) == 1)
        || (!entity->flipX && (s8)Entity_GetTargetDirection(entity) == -1))
    {
        if (Entity_GetTargetDistance(entity) <= range)
            return 1;
    }
    return 0;
}

#endif /* ENEMY_COMMON_H */
