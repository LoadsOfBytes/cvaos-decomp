#ifndef RED_SOUL_SKILLS_SHARED_H
#define RED_SOUL_SKILLS_SHARED_H

/* Functions of soul/red_soul_skills_shared.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

/* Red soul / Julius sub-weapon entry (sSomaRedSoulInfo, sJuliusSubweaponInfo;
 * RedSoul_GetInfo): update function of the created entity, cast animation
 * kind, MP cost, limit of active entities, base attack power and a
 * parameter passed to the entity (RedSoulWork.param).
 */
struct RedSoulInfo {
    /* 0x00 */ EntityFunc updateFunc;
    /* 0x04 */ u16 castAnimKind;
    /* 0x06 */ s16 mpCost;
    /* 0x08 */ u8 activeEntityLimit;
    /* 0x09 */ u8 pad_9;
    /* 0x0A */ u16 baseAttack;
    /* 0x0C */ u16 attackAttributes; // ATTACK_ATTR_*
    /* 0x0E */ u16 param;
}; /* size = 0x10 */

extern const struct RedSoulInfo sSomaRedSoulInfo[]; /* Soma (currentCharacter == 0) */
extern const struct RedSoulInfo sJuliusSubweaponInfo[]; /* Julius mode */

extern u8 RedSoul_GetCastAnim(s32 pose);
extern u8 RedSoul_GetActiveLimit(void);
extern struct Entity *Player_GetSelectedOrNearestTarget(struct Entity *entity);
extern s32 Entity_IsOffscreenOrInactive(struct Entity *entity, s32 margin);
extern void Entity_SetAttackBoxFromFrame(struct Entity *entity);
extern void RedSoul_RemoveActiveEntity(struct Entity *soul);
extern void RedSoulEffect_UpdateAccelerated(struct Entity *entity);
extern void SoulBoneFragment_Update(struct Entity *entity);
extern void SoulAttack_MarkHit(struct Entity *entity);
extern void RedSoul_AnchorToHitTargetTimed(struct Entity *entity, struct Entity *target); // TODO: verify types
extern void Soul_DrawWithPaletteInvert(struct Entity *entity);
extern void Effect_UpdateBallisticDebris(struct Entity *entity);
extern void BoneSoul_OnPlayerContact(struct Entity *entity);
extern void SkillMermanDropletUpdate(struct Entity *entity);
extern void Entity_DrawWithVelocityCopies(struct Entity *entity);
extern void RedSoul_AnchorToHitTarget(struct Entity *entity, struct Entity *target);
extern void SkillCockatriceDraw(struct Entity *entity);

extern const struct RedSoulInfo *RedSoul_GetLastUsedInfo(void);
extern const struct RedSoulInfo *RedSoul_GetInfo(u8 soul);
extern u32 Entity_StepAngleTowardPoint(struct Entity *entity, s32 x, s32 y, s32 angle, s32 turn);
extern u16 Entity_AngleToPoint(struct Entity *entity, s32 x, s32 y);
/* The same function for callers that were compiled without a prototype
 * (implicit int): result and arguments are not narrowed. */
extern s32 Entity_AngleToPointWide(struct Entity *entity, s32 x, s32 y) asm("Entity_AngleToPoint");

#endif /* RED_SOUL_SKILLS_SHARED_H */
