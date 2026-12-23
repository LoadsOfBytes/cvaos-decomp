/*
 * sBlueSoulInfo: generated from the ROM (struct fields that are zero are left
 * out).
 */
#include "types.h"
#include "data/player_data.h"
#include "constants/soul_ids.h"
#include "constants/soul_state_flags.h"

void SkillFlyingArmorUse(struct EwramData_EntityData *entity);
void SkillGiantBatUse(struct EwramData_EntityData *entity);
void SkillBlackPantherUse(struct EwramData_EntityData *entity);
void SkillBuerUse(struct EwramData_EntityData *entity);
void Skill_Witch_GiantGhost_Use(struct EwramData_EntityData *entity);
void SkillFinalGuardUse(struct EwramData_EntityData *entity);
void SkillGreatArmorUse(struct EwramData_EntityData *entity);
void SkillCatoblepasUse(struct EwramData_EntityData *entity);
void SkillBonePillarUse(struct EwramData_EntityData *entity);
void SkillCagnazzoUse(struct EwramData_EntityData *entity);
void SkillBigGolemUse(struct EwramData_EntityData *entity);
void SkillShadowKnightUse(struct EwramData_EntityData *entity);
void SkillCreakingSkullUse(struct EwramData_EntityData *entity);
void SkillMedusaHeadUse(struct EwramData_EntityData *entity);
void SkillPersephoneUse(struct EwramData_EntityData *entity);
void SkillAluraUneUse(struct EwramData_EntityData *entity);
void Skill_Devil_Manticore_Curly_Use(struct EwramData_EntityData *entity);
void SkillSkyFishUse(struct EwramData_EntityData *entity);
void SkillImpUse(struct EwramData_EntityData *entity);
void SkillAlastorUse(struct EwramData_EntityData *entity);
void SkillDeathUse(struct EwramData_EntityData *entity);

const struct BlueSoulInfo sBlueSoulInfo[] = {
    [SOUL_NONE] = {
    },
    [BLUE_SOUL_FLYING_ARMOR] = {
        .updateFunc = SkillFlyingArmorUse,
        .mpPerSecond = 5,
        .activationFlags = 0x1,
        .effectValue = SOUL_STATE_SLOW_FALL,
    },
    [BLUE_SOUL_GIANT_BAT] = {
        .updateFunc = SkillGiantBatUse,
        .mpPerSecond = 30,
        .activationFlags = 0x2,
    },
    [BLUE_SOUL_BLACK_PANTHER] = {
        .updateFunc = SkillBlackPantherUse,
        .mpPerSecond = 2,
        .activationFlags = 0x1,
        .effectValue = SOUL_STATE_DASH,
    },
    [BLUE_SOUL_BUER] = {
        .updateFunc = SkillBuerUse,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
    },
    [BLUE_SOUL_WITCH] = {
        .updateFunc = Skill_Witch_GiantGhost_Use,
        .mpPerSecond = 3,
        .activationFlags = 0x2,
    },
    [BLUE_SOUL_GIANT_GHOST] = {
        .updateFunc = Skill_Witch_GiantGhost_Use,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
        .effectValue = 0x1,
    },
    [BLUE_SOUL_FINAL_GUARD] = {
        .updateFunc = SkillFinalGuardUse,
        .mpPerSecond = 60,
        .activationFlags = 0x1,
    },
    [BLUE_SOUL_GREAT_ARMOR] = {
        .updateFunc = SkillGreatArmorUse,
        .mpPerSecond = 60,
        .activationFlags = 0x1,
    },
    [BLUE_SOUL_CATOBLEPAS] = {
        .updateFunc = SkillCatoblepasUse,
        .mpPerSecond = 15,
        .activationFlags = 0x1,
    },
    [BLUE_SOUL_BONE_PILLAR] = {
        .updateFunc = SkillBonePillarUse,
        .mpPerSecond = 30,
        .activationFlags = 0x1,
    },
    [BLUE_SOUL_CAGNAZZO] = {
        .updateFunc = SkillCagnazzoUse,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
    },
    [BLUE_SOUL_BIG_GOLEM] = {
        .updateFunc = SkillBigGolemUse,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
    },
    [BLUE_SOUL_SHADOW_KNIGHT] = {
        .updateFunc = SkillShadowKnightUse,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
    },
    [BLUE_SOUL_CREAKING_SKULL] = {
        .updateFunc = SkillCreakingSkullUse,
        .mpPerSecond = 5,
        .activationFlags = 0x2,
    },
    [BLUE_SOUL_MEDUSA_HEAD] = {
        .updateFunc = SkillMedusaHeadUse,
        .mpPerSecond = 10,
        .activationFlags = 0x1,
    },
    [BLUE_SOUL_PERSEPHONE] = {
        .updateFunc = SkillPersephoneUse,
        .mpPerSecond = 15,
        .activationFlags = 0x1,
    },
    [BLUE_SOUL_ALURA_UNE] = {
        .updateFunc = SkillAluraUneUse,
        .mpPerSecond = 60,
        .activationFlags = 0x1,
    },
    [BLUE_SOUL_DEVIL] = {
        .updateFunc = Skill_Devil_Manticore_Curly_Use,
        .mpPerSecond = 30,
        .activationFlags = 0x1,
    },
    [BLUE_SOUL_MANTICORE] = {
        .updateFunc = Skill_Devil_Manticore_Curly_Use,
        .mpPerSecond = 30,
        .activationFlags = 0x1,
        .effectValue = 0x1,
    },
    [BLUE_SOUL_CURLY] = {
        .updateFunc = Skill_Devil_Manticore_Curly_Use,
        .mpPerSecond = 30,
        .activationFlags = 0x1,
        .effectValue = 0x2,
    },
    [BLUE_SOUL_SKY_FISH] = {
        .updateFunc = SkillSkyFishUse,
        .mpPerSecond = 60,
        .activationFlags = 0x1,
    },
    [BLUE_SOUL_IMP] = {
        .updateFunc = SkillImpUse,
        .mpPerSecond = 3,
        .activationFlags = 0x2,
    },
    [BLUE_SOUL_ALASTOR] = {
        .updateFunc = SkillAlastorUse,
        .mpPerSecond = 3,
        .activationFlags = 0x2,
    },
    [BLUE_SOUL_DEATH] = {
        .updateFunc = SkillDeathUse,
        .mpPerSecond = 10,
        .activationFlags = 0x2,
    },
};
