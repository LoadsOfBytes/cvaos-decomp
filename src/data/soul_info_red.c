/*
 * sSomaRedSoulInfo: generated from the ROM (struct fields that are zero are
 * left out).
 */
#include "types.h"
#include "red_soul_skills_shared.h"
#include "constants/attack_attributes.h"
#include "constants/soul_ids.h"

void SkillWingedSkeletonUse(struct Entity *entity);
void SkillBatUse(struct Entity *entity);
void Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use(struct Entity *entity);
void SkillMermanUse(struct Entity *entity);
void SkillAxeArmorUse(struct Entity *entity);
void SkillSkullArcherUse(struct Entity *entity);
void SkillKillerFishUse(struct Entity *entity);
void SkillBlueCrowUse(struct Entity *entity);
void SkillGhostUse(struct Entity *entity);
void SkillSirenUse(struct Entity *entity);
void SkillTinyDevilUse(struct Entity *entity);
void SkillDurgaUse(struct Entity *entity);
void SkillStudentWitchUse(struct Entity *entity);
void SkillArachneUse(struct Entity *entity);
void SkillFleamanUse(struct Entity *entity);
void Skill_EvilButcher_Ripper_Use(struct Entity *entity);
void SkillAltairUse(struct Entity *entity);
void SkillCockatriceUse(struct Entity *entity);
void SkillWerewolfUse(struct Entity *entity);
void SkillHarpyUse(struct Entity *entity);
void SkillUneUse(struct Entity *entity);
void SkillNeedlesUse(struct Entity *entity);
void SkillManEaterUse(struct Entity *entity);
void SkillUkobackUse(struct Entity *entity);
void SkillFishHeadUse(struct Entity *entity);
void SkillDiscArmorUse(struct Entity *entity);
void SkillNightmareUse(struct Entity *entity);
void SkillSlimeUse(struct Entity *entity);
void SkillDryadUse(struct Entity *entity);
void Skill_Werejaguar_Weretiger_Use(struct Entity *entity);
void SkillBiphronUse(struct Entity *entity);
void SkillMandragoraUse(struct Entity *entity);
void SkillBeamSkeletonUse(struct Entity *entity);
void SkillSkullMillioneUse(struct Entity *entity);
void SkillGladiatorUse(struct Entity *entity);
void SkillDemonLordUse(struct Entity *entity);
void SkillFlameDemonUse(struct Entity *entity);
void SkillLightningDollUse(struct Entity *entity);
void SkillValkyrieUse(struct Entity *entity);
void SkillRedMinotaurUse(struct Entity *entity);
void SkillLegionUse(struct Entity *entity);
void SkillBaloreUse(struct Entity *entity);
void SkillKillerDollUse(struct Entity *entity);
void SkillNemesisUse(struct Entity *entity);
void SkillKillerMantleUse(struct Entity *entity);
void SkillKyomaDemonUse(struct Entity *entity);
void SkillChronomageUse(struct Entity *entity);

const struct RedSoulInfo sSomaRedSoulInfo[] = {
    [SOUL_NONE] = {
    },
    [RED_SOUL_WINGED_SKELETON] = {
        .updateFunc = SkillWingedSkeletonUse,
        .mpCost = 12,
        .activeEntityLimit = 6,
        .baseAttack = 45,
        .attackAttributes = ATTACK_ATTR_SLASH,
    },
    [RED_SOUL_BAT] = {
        .updateFunc = SkillBatUse,
        .mpCost = 5,
        .activeEntityLimit = 3,
        .baseAttack = 60,
    },
    [RED_SOUL_SKELETON] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 8,
        .activeEntityLimit = 3,
        .baseAttack = 75,
        .param = 3,
    },
    [RED_SOUL_MERMAN] = {
        .updateFunc = SkillMermanUse,
        .mpCost = 14,
        .activeEntityLimit = 1,
        .baseAttack = 65,
        .attackAttributes = ATTACK_ATTR_WATER,
    },
    [RED_SOUL_AXE_ARMOR] = {
        .updateFunc = SkillAxeArmorUse,
        .mpCost = 22,
        .activeEntityLimit = 3,
        .baseAttack = 60,
        .attackAttributes = ATTACK_ATTR_SLASH,
        .param = 6,
    },
    [RED_SOUL_SKULL_ARCHER] = {
        .updateFunc = SkillSkullArcherUse,
        .mpCost = 8,
        .activeEntityLimit = 4,
        .baseAttack = 80,
        .attackAttributes = ATTACK_ATTR_SLASH,
    },
    [RED_SOUL_KILLER_FISH] = {
        .updateFunc = SkillKillerFishUse,
        .mpCost = 16,
        .activeEntityLimit = 3,
        .baseAttack = 180,
        .attackAttributes = ATTACK_ATTR_SLASH,
    },
    [RED_SOUL_BLUE_CROW] = {
        .updateFunc = SkillBlueCrowUse,
        .mpCost = 10,
        .activeEntityLimit = 3,
        .baseAttack = 65,
    },
    [RED_SOUL_ZOMBIE_SOLDIER] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 14,
        .activeEntityLimit = 3,
        .baseAttack = 100,
        .attackAttributes = ATTACK_ATTR_FIRE,
        .param = 5,
    },
    [RED_SOUL_GHOST] = {
        .updateFunc = SkillGhostUse,
        .mpCost = 16,
        .activeEntityLimit = 2,
        .baseAttack = 65,
        .attackAttributes = ATTACK_ATTR_HOLY,
    },
    [RED_SOUL_SIREN] = {
        .updateFunc = SkillSirenUse,
        .mpCost = 10,
        .activeEntityLimit = 8,
        .baseAttack = 60,
        .attackAttributes = ATTACK_ATTR_CURSE,
    },
    [RED_SOUL_TINY_DEVIL] = {
        .updateFunc = SkillTinyDevilUse,
        .mpCost = 18,
        .activeEntityLimit = 1,
        .baseAttack = 70,
        .attackAttributes = ATTACK_ATTR_SLASH,
    },
    [RED_SOUL_DURGA] = {
        .updateFunc = SkillDurgaUse,
        .mpCost = 20,
        .activeEntityLimit = 3,
        .baseAttack = 90,
        .attackAttributes = ATTACK_ATTR_SLASH,
    },
    [RED_SOUL_ROCK_ARMOR] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 22,
        .activeEntityLimit = 2,
        .baseAttack = 120,
    },
    [RED_SOUL_STUDENT_WITCH] = {
        .updateFunc = SkillStudentWitchUse,
        .mpCost = 20,
        .activeEntityLimit = 5,
        .baseAttack = 65,
    },
    [RED_SOUL_ARACHNE] = {
        .updateFunc = SkillArachneUse,
        .mpCost = 15,
        .activeEntityLimit = 2,
        .baseAttack = 87,
        .param = 6,
    },
    [RED_SOUL_FLEAMAN] = {
        .updateFunc = SkillFleamanUse,
        .mpCost = 15,
        .activeEntityLimit = 3,
        .baseAttack = 75,
    },
    [RED_SOUL_EVIL_BUTCHER] = {
        .updateFunc = Skill_EvilButcher_Ripper_Use,
        .mpCost = 5,
        .activeEntityLimit = 5,
        .baseAttack = 55,
        .attackAttributes = ATTACK_ATTR_SLASH,
    },
    [RED_SOUL_WAITER_SKELETON] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 30,
        .activeEntityLimit = 1,
        .baseAttack = 60,
        .param = 1,
    },
    [RED_SOUL_ALTAIR] = {
        .updateFunc = SkillAltairUse,
        .mpCost = 22,
        .activeEntityLimit = 3,
        .baseAttack = 95,
    },
    [RED_SOUL_MUDMAN] = {
        .updateFunc = SkillArachneUse,
        .mpCost = 20,
        .activeEntityLimit = 5,
        .baseAttack = 110,
        .param = 7,
    },
    [RED_SOUL_COCKATRICE] = {
        .updateFunc = SkillCockatriceUse,
        .mpCost = 24,
        .activeEntityLimit = 1,
        .baseAttack = 134,
        .attackAttributes = ATTACK_ATTR_PETRIFY,
    },
    [RED_SOUL_WEREWOLF] = {
        .updateFunc = SkillWerewolfUse,
        .mpCost = 28,
        .activeEntityLimit = 3,
        .baseAttack = 70,
        .attackAttributes = ATTACK_ATTR_FIRE,
    },
    [RED_SOUL_HARPY] = {
        .updateFunc = SkillHarpyUse,
        .mpCost = 25,
        .activeEntityLimit = 1,
        .baseAttack = 100,
        .attackAttributes = ATTACK_ATTR_SLASH,
        .param = 2,
    },
    [RED_SOUL_UNE] = {
        .updateFunc = SkillUneUse,
        .mpCost = 20,
        .activeEntityLimit = 5,
        .baseAttack = 85,
    },
    [RED_SOUL_NEEDLES] = {
        .updateFunc = SkillNeedlesUse,
        .mpCost = 15,
        .activeEntityLimit = 5,
        .baseAttack = 90,
        .attackAttributes = ATTACK_ATTR_SLASH,
    },
    [RED_SOUL_MAN_EATER] = {
        .updateFunc = SkillManEaterUse,
        .mpCost = 22,
        .activeEntityLimit = 5,
        .baseAttack = 108,
        .attackAttributes = ATTACK_ATTR_WATER,
    },
    [RED_SOUL_UKOBACK] = {
        .updateFunc = SkillUkobackUse,
        .mpCost = 12,
        .activeEntityLimit = 5,
        .baseAttack = 130,
        .attackAttributes = ATTACK_ATTR_FIRE,
    },
    [RED_SOUL_FISH_HEAD] = {
        .updateFunc = SkillFishHeadUse,
        .mpCost = 18,
        .activeEntityLimit = 3,
        .baseAttack = 115,
        .attackAttributes = ATTACK_ATTR_FIRE,
    },
    [RED_SOUL_DISC_ARMOR] = {
        .updateFunc = SkillDiscArmorUse,
        .mpCost = 34,
        .activeEntityLimit = 1,
        .baseAttack = 150,
        .attackAttributes = ATTACK_ATTR_SLASH,
    },
    [RED_SOUL_NIGHTMARE] = {
        .updateFunc = SkillNightmareUse,
        .mpCost = 30,
        .activeEntityLimit = 2,
        .baseAttack = 228,
        .attackAttributes = ATTACK_ATTR_FIRE,
    },
    [RED_SOUL_SLIME] = {
        .updateFunc = SkillSlimeUse,
        .mpCost = 20,
        .activeEntityLimit = 2,
        .baseAttack = 140,
    },
    [RED_SOUL_DRYAD] = {
        .updateFunc = SkillDryadUse,
        .mpCost = 33,
        .activeEntityLimit = 1,
        .baseAttack = 59,
    },
    [RED_SOUL_RIPPER] = {
        .updateFunc = Skill_EvilButcher_Ripper_Use,
        .mpCost = 35,
        .activeEntityLimit = 3,
        .baseAttack = 65,
        .attackAttributes = ATTACK_ATTR_SLASH,
        .param = 1,
    },
    [RED_SOUL_WEREJAGUAR] = {
        .updateFunc = Skill_Werejaguar_Weretiger_Use,
        .castAnimKind = 2,
        .mpCost = 40,
        .activeEntityLimit = 1,
        .baseAttack = 260,
        .param = 1,
    },
    [RED_SOUL_WERETIGER] = {
        .updateFunc = Skill_Werejaguar_Weretiger_Use,
        .castAnimKind = 1,
        .mpCost = 40,
        .activeEntityLimit = 1,
        .baseAttack = 280,
    },
    [RED_SOUL_BIPHRON] = {
        .updateFunc = SkillBiphronUse,
        .mpCost = 35,
        .activeEntityLimit = 1,
        .baseAttack = 85,
        .attackAttributes = ATTACK_ATTR_FIRE,
    },
    [RED_SOUL_MANDRAGORA] = {
        .updateFunc = SkillMandragoraUse,
        .mpCost = 110,
        .activeEntityLimit = 1,
        .baseAttack = 400,
        .attackAttributes = ATTACK_ATTR_FIRE,
    },
    [RED_SOUL_BEAM_SKELETON] = {
        .updateFunc = SkillBeamSkeletonUse,
        .mpCost = 28,
        .activeEntityLimit = 2,
        .baseAttack = 180,
        .attackAttributes = ATTACK_ATTR_FIRE,
    },
    [RED_SOUL_SKULL_MILLIONE] = {
        .updateFunc = SkillSkullMillioneUse,
        .mpCost = 25,
        .activeEntityLimit = 1,
        .baseAttack = 180,
        .attackAttributes = ATTACK_ATTR_SLASH | ATTACK_ATTR_POISON,
    },
    [RED_SOUL_GIANT_SKELETON] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 19,
        .activeEntityLimit = 1,
        .baseAttack = 163,
        .param = 4,
    },
    [RED_SOUL_GLADIATOR] = {
        .updateFunc = SkillGladiatorUse,
        .mpCost = 30,
        .activeEntityLimit = 2,
        .baseAttack = 182,
        .attackAttributes = ATTACK_ATTR_SLASH,
    },
    [RED_SOUL_DEMON_LORD] = {
        .updateFunc = SkillDemonLordUse,
        .mpCost = 38,
        .activeEntityLimit = 2,
        .baseAttack = 200,
        .attackAttributes = ATTACK_ATTR_FIRE,
    },
    [RED_SOUL_FLAME_DEMON] = {
        .updateFunc = SkillFlameDemonUse,
        .mpCost = 44,
        .activeEntityLimit = 1,
        .baseAttack = 124,
        .attackAttributes = ATTACK_ATTR_FIRE,
    },
    [RED_SOUL_LIGHTNING_DOLL] = {
        .updateFunc = SkillLightningDollUse,
        .mpCost = 46,
        .activeEntityLimit = 1,
        .baseAttack = 196,
        .attackAttributes = ATTACK_ATTR_THUNDER,
    },
    [RED_SOUL_VALKYRIE] = {
        .updateFunc = SkillValkyrieUse,
        .mpCost = 50,
        .activeEntityLimit = 1,
        .baseAttack = 300,
        .attackAttributes = ATTACK_ATTR_HOLY,
    },
    [RED_SOUL_BOMBER_ARMOR] = {
        .updateFunc = Skill_Skeleton_ZombieSoldier_RockArmor_WaiterSkeleton_GiantSkeleton_BomberArmor_Use,
        .mpCost = 80,
        .activeEntityLimit = 2,
        .baseAttack = 420,
        .attackAttributes = ATTACK_ATTR_FIRE,
        .param = 2,
    },
    [RED_SOUL_RED_MINOTAUR] = {
        .updateFunc = SkillRedMinotaurUse,
        .mpCost = 150,
        .activeEntityLimit = 1,
        .baseAttack = 760,
        .attackAttributes = ATTACK_ATTR_SLASH,
    },
    [RED_SOUL_LEGION] = {
        .updateFunc = SkillLegionUse,
        .mpCost = 66,
        .activeEntityLimit = 1,
        .baseAttack = 320,
        .attackAttributes = ATTACK_ATTR_DARK,
    },
    [RED_SOUL_BALORE] = {
        .updateFunc = SkillBaloreUse,
        .castAnimKind = 3,
        .mpCost = 120,
        .activeEntityLimit = 1,
        .baseAttack = 660,
    },
    [RED_SOUL_KILLER_DOLL] = {
        .updateFunc = SkillKillerDollUse,
        .mpCost = 20,
        .activeEntityLimit = 1,
    },
    [RED_SOUL_NEMESIS] = {
        .updateFunc = SkillNemesisUse,
        .mpCost = 65,
        .activeEntityLimit = 1,
    },
    [RED_SOUL_KILLER_MANTLE] = {
        .updateFunc = SkillKillerMantleUse,
        .mpCost = 19,
        .activeEntityLimit = 1,
        .baseAttack = 199,
        .attackAttributes = ATTACK_ATTR_HP_MP_SWAP,
    },
    [RED_SOUL_KYOMA_DEMON] = {
        .updateFunc = SkillKyomaDemonUse,
        .mpCost = 80,
        .activeEntityLimit = 1,
        .baseAttack = 1,
    },
    [RED_SOUL_CHRONOMAGE] = {
        .updateFunc = SkillChronomageUse,
        .mpCost = 96,
        .activeEntityLimit = 1,
        .param = 300,
    },
};
