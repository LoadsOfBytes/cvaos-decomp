#ifndef PLAYER_CORE_H
#define PLAYER_CORE_H

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"
#include "structs/equipment_stats.h"
#include "constants/hit_reactions.h"

extern void DebugRoom_FrameHook(void);
extern void Player_MarkAttackContact(void); // TODO: Unused param_0 and param_1, both struct Entity *
extern void Player_SetVelocityWithBraking(s32 velocityX, s32 velocityY);
extern void Player_SetKnockbackVelocity(s32 vx, s32 vy);
extern void Player_QueueEntity(struct Entity *entity, u8 collisionFlags);
extern s32 Player_GetFocusedActionFlags(void);
extern u8 Player_HasAbilityOneBased(s32 abilityIndexOneBased);
extern s32 Player_IsBusy(void);
extern void Player_EquipSoulsAndRestore(u8 redSoulId, u8 blueSoulId, u8 yellowSoulId);
extern void Player_SetXFraction(s32 fraction);
extern void Player_SetYFraction(s32 fraction);
extern void Player_RestoreHPAndMP(void);
extern s32 Player_IsBossTargetLowHp(void);
extern s32 Player_TryStartAnimation(struct Entity *entity, u8 animationIndex, u8 flags);
extern void Player_DrawWithOffset(struct Entity *entity);
extern void ButtonConfig_ResetDefaultsWrapper(void);
extern void Player_DrawMirrored(struct Entity *entity);
extern void Player_SetContactImmunity(s32 immunityValue);
extern u16 Player_CalculateAttackPower(u16 attackCategory);

struct PlayerContactDamage {
    u16 attack;
    u16 attributes;
    u16 unused; /* set by the callers, never read */
    u16 reaction; /* HIT_REACTION_* */
    u32 sourceX; /* 16.16 coordinate bits; original unsigned storage */
    u32 sourceY; /* 16.16 coordinate bits; original unsigned storage */
};
extern void Player_ApplyContactDamage(struct PlayerContactDamage *contactDamage);

/* Contact damage from an enemy body: attack of the entity, source at its position. */
static inline void Entity_DamagePlayerOnContact(struct Entity *entity, u16 attributes, u16 unused, u16 reaction)
{
    struct PlayerContactDamage contactDamage;

    contactDamage.attack = entity->attack;
    contactDamage.attributes = attributes;
    contactDamage.unused = unused;
    contactDamage.reaction = reaction;
    contactDamage.sourceX = entity->posX.whole;
    contactDamage.sourceY = entity->posY.whole;
    Player_ApplyContactDamage(&contactDamage);
}

extern s32 Player_TrackEntity(struct Entity *entity);
extern void Player_UpdateStatusAndRegen(struct Entity *entity);
extern void Player_RecalculateAttackDefense(void);
extern void PlayerStatusIcon_Update(struct Entity *entity);
extern s32 PlayerState_GetUnusedHalfword(void);
extern void Player_PruneTrackedEntities(void);
extern void Player_ClearStatusBit(s32 bitIndex);
extern void Player_UnusedStub0(void);
extern void Player_UnusedStub1(void);
extern void Player_UnusedStub2(void);
extern s32 Player_TestSoulStateFlags(s32 mask);
extern void Player_ClearStatusEffects(s32 mask);
extern void Player_SetStatusEffects(s32 mask, u16 timerValue);
extern void Player_CopyBaseStats(void);
extern void Player_AddPreparedStat(u16 statIndex, u16 amount);
extern s16 Player_CalculateAttack(s16 statValue);
extern s16 Player_CalculateDefense(s16 statValue);
extern void Player_ApplyPreparedStats(void);
extern void Player_RestoreHP(s32 amount);
extern void Player_RestoreMP(s32 amount);
extern void Player_ConsumeMP(s32 amount);
extern s32 Player_RegisterSolidObject(struct Entity *entity, const struct SolidObjectCallbackStorage *callbackTable);
extern void Player_ClearSolidObject(void);
extern s32 Player_GetSolidObjectFlags(void);
extern s32 SolidObject_NoCorrection(void);
extern s32 SolidObject_NoCarry(void);
extern void Player_SpawnStatusIcon(s32 statusIndex);
extern void Player_StartContactImmunity(u8 frames);
extern void Player_ResetContactImmunity(void);
extern void Player_LockAndCancelAllSouls(void);
extern void Player_ClearStatusFlags(s32 mask);
extern void Player_UnusedStub3(void);
extern void WeaponMelee_Update(struct Entity *entity);
extern void WeaponHeavy_Update(struct Entity *entity);
extern void Effect_UpdateGunCasing(struct Entity *entity);
extern void WeaponGun_Update(struct Entity *entity);
extern void WeaponValmanway_Update(struct Entity *entity);
extern struct Entity *Weapon_CreateAttackEntity(struct Entity *entity);
extern void JuliusWhipAttack_Update(struct Entity *entity);
extern struct Entity *Julius_CreateWhipAttackEntity(struct Entity *entity);

extern const struct WeaponInfo *Weapon_GetInfo(u8 weaponId);
extern const struct WeaponInfo *Weapon_GetEquippedInfo(void);
extern const struct WeaponInfo *Weapon_GetAttackerInfo(s32 slot);

extern u8 Weapon_GetPlayerAttackAnim(s32 attackType);
extern s32 Weapon_KeepsAttackOnLanding(void);
extern void WeaponAttack_OnHit(struct Entity *entity, struct Entity *attacker); // TODO: param_0?
extern void WeaponGun_OnHit(struct Entity *entity, struct Entity *attacker);
extern void WeaponGun_Draw(struct Entity *entity);
extern struct Entity *RedSoul_CreateEntity(struct Entity *owner, EntityFunc update);
extern void RedSoul_CancelAll(void);
extern void RedSoulTrail_Update(struct Entity *entity);
extern struct Entity *RedSoul_CreateTrailCopy(struct Entity *entity, u8 delay);
extern s32 Entity_DropToFloor(struct Entity *entity);
extern void RedSoulAnchor_Update(struct Entity *entity);
extern void Skill_EvilButcher_Ripper_Use(struct Entity *entity);
extern void SkillBoomerangProjectileUpdate(struct Entity *entity);
extern void SkillAxeArmorTrailUpdate(struct Entity *entity);
extern void SkillAxeArmorUse(struct Entity *entity);
extern void HomingSoulProjectile_Update(struct Entity *entity);
extern void SkillChronomageUse(struct Entity *entity);
extern s32 Sprite_GetFirstBoxCenter(struct Entity *entity, u32 *outX, u32 *outY);
extern void SkillValkyrieUse(struct Entity *entity);
extern void SkillKillerDollUse(struct Entity *entity);
extern void SkillNemesisUse(struct Entity *entity);
extern u8 RedSoul_FindFreeEntitySlot(void);

extern s32 RandomSigned(u32 range);
extern void HomingSoulProjectile_OnPlayerContact(struct Entity *entity, struct Entity *unused); // defined with one parameter
extern void Entity_PlaceRelativeTo(struct Entity *entity, struct Entity *anchor, u16 offsetX, u16 offsetY);
/* The same function for callers that were compiled without a prototype
 * (implicit int): the arguments are not narrowed. */
extern void Entity_PlaceRelativeToWide(struct Entity *entity, struct Entity *anchor, s32 offsetX, s32 offsetY) asm("Entity_PlaceRelativeTo");

#endif /* PLAYER_CORE_H */
