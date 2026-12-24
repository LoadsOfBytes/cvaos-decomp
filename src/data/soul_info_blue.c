/*
 * sBlueSoulInfo: generated from the ROM (struct fields that are zero are left
 * out).
 */
#include "types.h"
#include "data/player_data.h"
#include "constants/soul_ids.h"
#include "constants/soul_state_flags.h"

void SkillFlyingArmorUse(struct Entity *entity);
void SkillGiantBatUse(struct Entity *entity);
void SkillBlackPantherUse(struct Entity *entity);
void SkillBuerUse(struct Entity *entity);
void Skill_Witch_GiantGhost_Use(struct Entity *entity);
void SkillFinalGuardUse(struct Entity *entity);
void SkillGreatArmorUse(struct Entity *entity);
void SkillCatoblepasUse(struct Entity *entity);
void SkillBonePillarUse(struct Entity *entity);
void SkillCagnazzoUse(struct Entity *entity);
void SkillBigGolemUse(struct Entity *entity);
void SkillShadowKnightUse(struct Entity *entity);
void SkillCreakingSkullUse(struct Entity *entity);
void SkillMedusaHeadUse(struct Entity *entity);
void SkillPersephoneUse(struct Entity *entity);
void SkillAluraUneUse(struct Entity *entity);
void Skill_Devil_Manticore_Curly_Use(struct Entity *entity);
void SkillSkyFishUse(struct Entity *entity);
void SkillImpUse(struct Entity *entity);
void SkillAlastorUse(struct Entity *entity);
void SkillDeathUse(struct Entity *entity);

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
