/*
 * sYellowSoulInfo: generated from the ROM (struct fields that are zero are
 * left out).
 */
#include "types.h"
#include "data/player_data.h"
#include "constants/attack_attributes.h"
#include "constants/soul_ids.h"
#include "constants/soul_state_flags.h"

void Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use(struct EwramData_EntityData *entity);
void SkillGiantWormUse(struct EwramData_EntityData *entity);
void SkillWoodenGolemUse(struct EwramData_EntityData *entity);
void SkillZombieUse(struct EwramData_EntityData *entity);
void SkillLubicantUse(struct EwramData_EntityData *entity);
void SkillHeadhunterUse(struct EwramData_EntityData *entity);
void SkillBasiliskUse(struct EwramData_EntityData *entity);
void Skill_PoisonWorm_Ectoplasm_Gargoyle_Use(struct EwramData_EntityData *entity);
void Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use(struct EwramData_EntityData *entity);
void YellowSoul_DoubleAttackOrDefense(struct EwramData_EntityData *entity);

const struct YellowSoulInfo sYellowSoulInfo[] = {
    [SOUL_NONE] = {
    },
    [YELLOW_SOUL_UNDINE] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_WALK_ON_WATER,
    },
    [YELLOW_SOUL_SKULA] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_SINK_IN_WATER,
    },
    [YELLOW_SOUL_ZOMBIE_OFFICER] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_JUMP_OUT_OF_KNOCKBACK,
    },
    [YELLOW_SOUL_IRON_GOLEM] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_STEADFAST,
    },
    [YELLOW_SOUL_DEAD_WARRIOR] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_CAST_DURING_ATTACK,
    },
    [YELLOW_SOUL_PEEPING_EYE] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_SEE_BREAKABLES,
    },
    [YELLOW_SOUL_SUCCUBUS] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_ABSORB_HP,
    },
    [YELLOW_SOUL_FLESH_GOLEM] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_EAT_ROTTEN_FOOD,
    },
    [YELLOW_SOUL_TSUCHINOKO] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_SHOP_DISCOUNT,
    },
    [YELLOW_SOUL_GIANT_WORM] = {
        .updateFunc = SkillGiantWormUse,
    },
    [YELLOW_SOUL_WOODEN_GOLEM] = {
        .updateFunc = SkillWoodenGolemUse,
    },
    [YELLOW_SOUL_ZOMBIE] = {
        .updateFunc = SkillZombieUse,
        .allowUnforcedRestart = 1,
    },
    [YELLOW_SOUL_LUBICANT] = {
        .updateFunc = SkillLubicantUse,
        .allowUnforcedRestart = 1,
    },
    [YELLOW_SOUL_HEADHUNTER] = {
        .updateFunc = SkillHeadhunterUse,
        .allowUnforcedRestart = 1,
    },
    [YELLOW_SOUL_BASILISK] = {
        .updateFunc = SkillBasiliskUse,
        .allowUnforcedRestart = 1,
    },
    [YELLOW_SOUL_ERINYS] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_EXP_BONUS,
    },
    [YELLOW_SOUL_MIMIC] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_DAMAGE_TO_GOLD,
    },
    [YELLOW_SOUL_ARC_DEMON] = {
        .updateFunc = Skill_Undine_Skula_ZombieOfficer_IronGolem_DeadWarrior_PeepingEye_Succubus_FleshGolem_Tsuchinoko_Erinys_Mimic_ArcDemon_Use,
        .effectValue = SOUL_STATE_DAMAGE_TO_MP,
    },
    [YELLOW_SOUL_POISON_WORM] = {
        .updateFunc = Skill_PoisonWorm_Ectoplasm_Gargoyle_Use,
        .effectValue = ATTACK_ATTR_POISON,
    },
    [YELLOW_SOUL_ECTOPLASM] = {
        .updateFunc = Skill_PoisonWorm_Ectoplasm_Gargoyle_Use,
        .effectValue = ATTACK_ATTR_CURSE,
    },
    [YELLOW_SOUL_GARGOYLE] = {
        .updateFunc = Skill_PoisonWorm_Ectoplasm_Gargoyle_Use,
        .effectValue = ATTACK_ATTR_PETRIFY,
    },
    [YELLOW_SOUL_SKELETON_KNIGHT] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectValue = 0x4,
    },
    [YELLOW_SOUL_MINOTAUR] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectValue = 0x8,
    },
    [YELLOW_SOUL_GOLEM] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectValue = 0xC,
    },
    [YELLOW_SOUL_TRITON] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectValue = 0x10,
    },
    [YELLOW_SOUL_WHITE_DRAGON] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x1,
        .effectValue = 0x4,
    },
    [YELLOW_SOUL_QUEZLCOATL] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x1,
        .effectValue = 0x8,
    },
    [YELLOW_SOUL_GORGON] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x1,
        .effectValue = 0xC,
    },
    [YELLOW_SOUL_DEAD_CRUSADER] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x1,
        .effectValue = 0x10,
    },
    [YELLOW_SOUL_RED_CROW] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x2,
        .effectValue = 0x4,
    },
    [YELLOW_SOUL_LILITH] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x2,
        .effectValue = 0x8,
    },
    [YELLOW_SOUL_BAEL] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x2,
        .effectValue = 0xC,
    },
    [YELLOW_SOUL_STOLAS] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x2,
        .effectValue = 0x10,
    },
    [YELLOW_SOUL_GHOST_DANCER] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x3,
        .effectValue = 0x4,
    },
    [YELLOW_SOUL_GREMLIN] = {
        .updateFunc = Skill_SkeletonKnight_Minotaur_Golem_Triton_WhiteDragon_Quezlcoatl_Gorgon_DeadCrusader_RedCrow_Lilith_Bael_Stolas_GhostDancer_Gremlin_Use,
        .allowUnforcedRestart = 1,
        .effectParam = 0x3,
        .effectValue = 0x8,
    },
    [36] = {
        .updateFunc = YellowSoul_DoubleAttackOrDefense,
    },
    [37] = {
        .updateFunc = YellowSoul_DoubleAttackOrDefense,
        .effectValue = 0x1,
    },
};
