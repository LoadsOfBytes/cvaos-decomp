/*
 * GreatArmor body part poses, generated from the ROM.
 * A pose row gives the (x, y) offset in pixels of each of the 14 parts;
 * the rest angles turn parts 2, 5, 8, 11, 12 and 13.
 * Angles use 0x10000 per full turn (ANGLE_360).
 * Indexed by entity->ext.joint.pose in great_armor.c (EnemyGreatArmorCreate, GreatArmor_UpdatePart).
 */
#include "types.h"
#include "data/enemy_data.h"
#include "constants/joint_poses.h"

const s8 sGreatArmorPoseOffsets[29][14][2] = {
    /* INITIAL, AWAKEN */
    { { -5, -56 }, { 4, -8 }, { 4, -31 }, { 5, -31 }, { 1, -78 }, { 1, -51 }, { 1, -49 },
      { 4, -8 }, { 4, -31 }, { 5, -31 }, { 6, -60 }, { 4, -69 }, { 6, -38 }, { 7, -57 } },
    /* STEP_TO_RIGHT */
    { { -5, -56 }, { 4, -11 }, { 5, -33 }, { 6, -33 }, { 1, -80 }, { 1, -53 }, { 1, -51 },
      { 4, -8 }, { 5, -31 }, { 6, -31 }, { 6, -62 }, { 4, -71 }, { 6, -40 }, { 7, -59 } },
    /* STAND_RIGHT */
    { { -1, -52 }, { -6, -8 }, { -1, -31 }, { 0, -31 }, { -3, -78 }, { 1, -51 }, { 1, -49 },
      { 14, -8 }, { 11, -31 }, { 12, -31 }, { 6, -60 }, { 2, -68 }, { -2, -40 }, { 4, -57 } },
    /* STEP_TO_LEFT */
    { { -5, -56 }, { 4, -8 }, { 5, -31 }, { 6, -31 }, { 1, -80 }, { 1, -53 }, { 1, -51 },
      { 4, -11 }, { 5, -33 }, { 6, -33 }, { 6, -62 }, { 4, -71 }, { 6, -40 }, { 7, -59 } },
    /* STAND_LEFT */
    { { -9, -52 }, { 14, -8 }, { 11, -31 }, { 12, -31 }, { -3, -78 }, { 1, -51 }, { 1, -49 },
      { -6, -8 }, { -1, -31 }, { 0, -31 }, { 6, -60 }, { 5, -68 }, { 12, -38 }, { 9, -57 } },
    /* TURN_HOP_TO_LEFT */
    { { -9, -56 }, { 4, -11 }, { 5, -33 }, { 6, -33 }, { 1, -80 }, { 1, -53 }, { 1, -51 },
      { 4, -8 }, { 5, -31 }, { 6, -31 }, { 6, -62 }, { 4, -71 }, { 6, -40 }, { 7, -59 } },
    /* TURN_LAND_RIGHT */
    { { -9, -52 }, { -6, -8 }, { -1, -31 }, { 0, -31 }, { 5, -78 }, { 1, -51 }, { 1, -49 },
      { 14, -8 }, { 11, -31 }, { 12, -31 }, { 6, -60 }, { 6, -68 }, { -2, -40 }, { 4, -57 } },
    /* TURN_HOP_TO_RIGHT */
    { { -9, -56 }, { 4, -8 }, { 5, -31 }, { 6, -31 }, { 1, -80 }, { 1, -53 }, { 1, -51 },
      { 4, -11 }, { 5, -33 }, { 6, -33 }, { 6, -62 }, { 4, -71 }, { 6, -40 }, { 7, -59 } },
    /* TURN_LAND_LEFT */
    { { -9, -52 }, { 14, -8 }, { 11, -31 }, { 12, -31 }, { 5, -78 }, { 1, -51 }, { 1, -49 },
      { -6, -8 }, { -1, -31 }, { 0, -31 }, { 6, -60 }, { 6, -68 }, { 12, -38 }, { 9, -57 } },
    /* SMASH_RIGHT_RAISE */
    { { -9, -51 }, { -6, -8 }, { -1, -31 }, { 0, -31 }, { 1, -78 }, { 1, -51 }, { 1, -50 },
      { 14, -8 }, { 11, -31 }, { 12, -31 }, { 6, -60 }, { 4, -71 }, { -2, -40 }, { 4, -57 } },
    /* SMASH_RIGHT_WIND_UP */
    { { -9, -51 }, { -6, -8 }, { -1, -31 }, { 0, -31 }, { 1, -78 }, { 1, -51 }, { 1, -50 },
      { 14, -8 }, { 11, -31 }, { 12, -31 }, { 6, -60 }, { 4, -71 }, { -2, -40 }, { 4, -57 } },
    /* SMASH_RIGHT_SWING, SMASH_RIGHT_IMPACT */
    { { -3, -54 }, { -11, -8 }, { -10, -31 }, { -9, -31 }, { -9, -76 }, { 1, -51 }, { -1, -48 },
      { 14, -8 }, { 7, -31 }, { 8, -31 }, { 6, -60 }, { -5, -63 }, { -2, -40 }, { 4, -57 } },
    /* SMASH_LEFT_RAISE */
    { { -11, -50 }, { 14, -8 }, { 11, -31 }, { 12, -31 }, { 1, -78 }, { 1, -51 }, { 1, -50 },
      { -6, -8 }, { -1, -31 }, { 0, -31 }, { 6, -60 }, { 5, -68 }, { 12, -38 }, { 9, -57 } },
    /* SMASH_LEFT_WIND_UP */
    { { -11, -50 }, { 14, -8 }, { 11, -31 }, { 12, -31 }, { 1, -78 }, { 1, -51 }, { 1, -50 },
      { -6, -8 }, { -1, -31 }, { 0, -31 }, { 6, -60 }, { 5, -68 }, { 12, -38 }, { 9, -57 } },
    /* SMASH_LEFT_SWING, SMASH_LEFT_IMPACT */
    { { -6, -53 }, { 14, -8 }, { 6, -31 }, { 8, -31 }, { -9, -76 }, { 1, -51 }, { -1, -48 },
      { -10, -8 }, { -8, -31 }, { -7, -31 }, { 6, -60 }, { -5, -63 }, { 12, -38 }, { 9, -57 } },
    /* GUARD_RIGHT */
    { { -7, -56 }, { -6, -8 }, { 1, -31 }, { 2, -31 }, { 1, -78 }, { 5, -51 }, { 5, -49 },
      { 22, -8 }, { 17, -31 }, { 18, -31 }, { 6, -60 }, { 9, -68 }, { -2, -40 }, { 4, -57 } },
    /* GUARD_LEFT */
    { { -7, -56 }, { 22, -8 }, { 17, -31 }, { 18, -31 }, { 1, -78 }, { 5, -51 }, { 5, -49 },
      { -6, -8 }, { 1, -31 }, { 2, -31 }, { 6, -60 }, { 10, -68 }, { 12, -38 }, { 9, -57 } },
    /* SWEEP_RIGHT_RAISE */
    { { -9, -51 }, { -6, -8 }, { -1, -31 }, { 0, -31 }, { 3, -80 }, { 3, -51 }, { 1, -50 },
      { 14, -8 }, { 11, -31 }, { 12, -31 }, { 6, -60 }, { 7, -72 }, { -2, -40 }, { 4, -57 } },
    /* SWEEP_RIGHT_WIND_UP */
    { { -9, -51 }, { -6, -8 }, { -1, -31 }, { 0, -31 }, { 4, -80 }, { 4, -51 }, { 1, -50 },
      { 14, -8 }, { 11, -31 }, { 12, -31 }, { 6, -60 }, { 8, -73 }, { -2, -40 }, { 4, -57 } },
    /* SWEEP_RIGHT_SWING, SWEEP_RIGHT_HIT */
    { { -3, -54 }, { -11, -8 }, { -10, -31 }, { -9, -31 }, { -9, -76 }, { 1, -51 }, { -1, -48 },
      { 14, -8 }, { 7, -31 }, { 8, -31 }, { 6, -60 }, { -6, -64 }, { -2, -40 }, { 4, -57 } },
    /* SWEEP_LEFT_RAISE */
    { { -11, -50 }, { 14, -8 }, { 11, -31 }, { 12, -31 }, { 3, -80 }, { 3, -51 }, { 1, -50 },
      { -6, -8 }, { -1, -31 }, { 0, -31 }, { 6, -60 }, { 7, -69 }, { 12, -38 }, { 9, -57 } },
    /* SWEEP_LEFT_WIND_UP */
    { { -11, -50 }, { 14, -8 }, { 11, -31 }, { 12, -31 }, { 4, -80 }, { 4, -51 }, { 1, -50 },
      { -6, -8 }, { -1, -31 }, { 0, -31 }, { 6, -60 }, { 8, -70 }, { 12, -38 }, { 9, -57 } },
    /* SWEEP_LEFT_SWING, SWEEP_LEFT_HIT */
    { { -6, -53 }, { 14, -8 }, { 6, -31 }, { 8, -31 }, { -9, -76 }, { 1, -51 }, { -1, -48 },
      { -10, -8 }, { -8, -31 }, { -7, -31 }, { 6, -60 }, { -6, -64 }, { 12, -38 }, { 9, -57 } },
    /* SHOCKWAVE_RIGHT_RAISE */
    { { -9, -51 }, { -6, -8 }, { 0, -31 }, { 1, -31 }, { 3, -79 }, { 4, -51 }, { 2, -50 },
      { 14, -8 }, { 12, -31 }, { 13, -31 }, { 6, -60 }, { 7, -72 }, { -2, -40 }, { 4, -57 } },
    /* SHOCKWAVE_RIGHT_CHARGE */
    { { -9, -51 }, { -6, -8 }, { 1, -31 }, { 2, -31 }, { 4, -79 }, { 6, -51 }, { 3, -50 },
      { 14, -8 }, { 13, -31 }, { 14, -31 }, { 6, -60 }, { 8, -73 }, { -2, -40 }, { 4, -57 } },
    /* SHOCKWAVE_RIGHT_SWING, SHOCKWAVE_RIGHT_IMPACT */
    { { -3, -54 }, { -6, -8 }, { -2, -31 }, { -1, -31 }, { -1, -79 }, { 0, -51 }, { -2, -48 },
      { 14, -8 }, { 10, -31 }, { 11, -31 }, { 6, -60 }, { 5, -69 }, { -2, -40 }, { 4, -57 } },
    /* SHOCKWAVE_LEFT_RAISE */
    { { -11, -50 }, { 14, -8 }, { 12, -31 }, { 13, -31 }, { 3, -79 }, { 4, -51 }, { 2, -50 },
      { -6, -8 }, { 0, -31 }, { 1, -31 }, { 6, -60 }, { 7, -69 }, { 12, -38 }, { 9, -57 } },
    /* SHOCKWAVE_LEFT_CHARGE */
    { { -11, -50 }, { 14, -8 }, { 13, -31 }, { 14, -31 }, { 4, -79 }, { 6, -51 }, { 3, -50 },
      { -6, -8 }, { 1, -31 }, { 2, -31 }, { 6, -60 }, { 8, -70 }, { 12, -38 }, { 9, -57 } },
    /* SHOCKWAVE_LEFT_SWING, SHOCKWAVE_LEFT_IMPACT */
    { { -6, -53 }, { 14, -8 }, { 10, -31 }, { 11, -31 }, { -1, -79 }, { 0, -51 }, { -2, -48 },
      { -6, -8 }, { -2, -31 }, { -1, -31 }, { 6, -60 }, { 5, -69 }, { 12, -38 }, { 9, -57 } },
};

#define POSE(i) ((const u8 *)sGreatArmorPoseOffsets[i])

const u8 *const sGreatArmorPartPoses[] = {
    [GREAT_ARMOR_POSE_INITIAL] = POSE(0),
    [GREAT_ARMOR_POSE_AWAKEN] = POSE(0),
    [GREAT_ARMOR_POSE_STEP_TO_RIGHT] = POSE(1),
    [GREAT_ARMOR_POSE_STAND_RIGHT] = POSE(2),
    [GREAT_ARMOR_POSE_STEP_TO_LEFT] = POSE(3),
    [GREAT_ARMOR_POSE_STAND_LEFT] = POSE(4),
    [GREAT_ARMOR_POSE_SMASH_RIGHT_RAISE] = POSE(9),
    [GREAT_ARMOR_POSE_SMASH_RIGHT_WIND_UP] = POSE(10),
    [GREAT_ARMOR_POSE_SMASH_RIGHT_SWING] = POSE(11),
    [GREAT_ARMOR_POSE_SMASH_RIGHT_IMPACT] = POSE(11),
    [GREAT_ARMOR_POSE_SMASH_LEFT_RAISE] = POSE(12),
    [GREAT_ARMOR_POSE_SMASH_LEFT_WIND_UP] = POSE(13),
    [GREAT_ARMOR_POSE_SMASH_LEFT_SWING] = POSE(14),
    [GREAT_ARMOR_POSE_SMASH_LEFT_IMPACT] = POSE(14),
    [GREAT_ARMOR_POSE_GUARD_RIGHT] = POSE(15),
    [GREAT_ARMOR_POSE_GUARD_LEFT] = POSE(16),
    [GREAT_ARMOR_POSE_SWEEP_RIGHT_RAISE] = POSE(17),
    [GREAT_ARMOR_POSE_SWEEP_RIGHT_WIND_UP] = POSE(18),
    [GREAT_ARMOR_POSE_SWEEP_RIGHT_SWING] = POSE(19),
    [GREAT_ARMOR_POSE_SWEEP_RIGHT_HIT] = POSE(19),
    [GREAT_ARMOR_POSE_SWEEP_LEFT_RAISE] = POSE(20),
    [GREAT_ARMOR_POSE_SWEEP_LEFT_WIND_UP] = POSE(21),
    [GREAT_ARMOR_POSE_SWEEP_LEFT_SWING] = POSE(22),
    [GREAT_ARMOR_POSE_SWEEP_LEFT_HIT] = POSE(22),
    [GREAT_ARMOR_POSE_SHOCKWAVE_RIGHT_RAISE] = POSE(23),
    [GREAT_ARMOR_POSE_SHOCKWAVE_RIGHT_CHARGE] = POSE(24),
    [GREAT_ARMOR_POSE_SHOCKWAVE_RIGHT_SWING] = POSE(25),
    [GREAT_ARMOR_POSE_SHOCKWAVE_RIGHT_IMPACT] = POSE(25),
    [GREAT_ARMOR_POSE_SHOCKWAVE_LEFT_RAISE] = POSE(26),
    [GREAT_ARMOR_POSE_SHOCKWAVE_LEFT_CHARGE] = POSE(27),
    [GREAT_ARMOR_POSE_SHOCKWAVE_LEFT_SWING] = POSE(28),
    [GREAT_ARMOR_POSE_SHOCKWAVE_LEFT_IMPACT] = POSE(28),
    [GREAT_ARMOR_POSE_TURN_HOP_TO_LEFT] = POSE(5),
    [GREAT_ARMOR_POSE_TURN_LAND_RIGHT] = POSE(6),
    [GREAT_ARMOR_POSE_TURN_HOP_TO_RIGHT] = POSE(7),
    [GREAT_ARMOR_POSE_TURN_LAND_LEFT] = POSE(8),
};

const s32 sGreatArmorPoseAngles[36][6] = {
    /* INITIAL */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0xC000, 0x15000 },
    /* AWAKEN */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x12000, 0x12000 },
    /* STEP_TO_RIGHT */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x12000, 0x12000 },
    /* STAND_RIGHT */
    { 0x10000, 0xF800, 0x10000, 0x10000, 0x13000, 0x13000 },
    /* STEP_TO_LEFT */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x12000, 0x12000 },
    /* STAND_LEFT */
    { 0x10000, 0xF800, 0x10000, 0x10000, 0x11000, 0x11000 },
    /* TURN_HOP_TO_LEFT */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x12000, 0x12000 },
    /* TURN_LAND_RIGHT */
    { 0x10000, 0x10800, 0x10000, 0x10000, 0x13000, 0x13000 },
    /* TURN_HOP_TO_RIGHT */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x12000, 0x12000 },
    /* TURN_LAND_LEFT */
    { 0x10000, 0x10800, 0x10000, 0x10000, 0x11000, 0x11000 },
    /* SMASH_RIGHT_RAISE */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x18800, 0x18800 },
    /* SMASH_RIGHT_WIND_UP */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x18C00, 0x18C00 },
    /* SMASH_RIGHT_SWING */
    { 0x10000, 0xF000, 0x10000, 0x10000, 0xE400, 0x11C00 },
    /* SMASH_RIGHT_IMPACT */
    { 0x10000, 0xF000, 0x10000, 0x10000, 0xE800, 0x12000 },
    /* SMASH_LEFT_RAISE */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x18800, 0x18800 },
    /* SMASH_LEFT_WIND_UP */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x18C00, 0x18C00 },
    /* SMASH_LEFT_SWING */
    { 0x10000, 0xF000, 0x10000, 0x10000, 0xE400, 0x11C00 },
    /* SMASH_LEFT_IMPACT */
    { 0x10000, 0xF000, 0x10000, 0x10000, 0xE800, 0x12000 },
    /* GUARD_RIGHT */
    { 0x10000, 0xF800, 0x10000, 0x10000, 0x14C00, 0x12800 },
    /* GUARD_LEFT */
    { 0x10000, 0xF800, 0x10000, 0x10000, 0x14C00, 0x12800 },
    /* SWEEP_RIGHT_RAISE */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x12000, 0x12800 },
    /* SWEEP_RIGHT_WIND_UP */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x12400, 0x12C00 },
    /* SWEEP_RIGHT_SWING */
    { 0x10000, 0xF000, 0x10000, 0x10000, 0xE800, 0x12000 },
    /* SWEEP_RIGHT_HIT */
    { 0x10000, 0xF000, 0x10000, 0x10000, 0xEA00, 0x12000 },
    /* SWEEP_LEFT_RAISE */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x12000, 0x12800 },
    /* SWEEP_LEFT_WIND_UP */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x12400, 0x12C00 },
    /* SWEEP_LEFT_SWING */
    { 0x10000, 0xF000, 0x10000, 0x10000, 0xE800, 0x12000 },
    /* SWEEP_LEFT_HIT */
    { 0x10000, 0xF000, 0x10000, 0x10000, 0xEA00, 0x12000 },
    /* SHOCKWAVE_RIGHT_RAISE */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0xE400, 0x12000 },
    /* SHOCKWAVE_RIGHT_CHARGE */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0xE000, 0x11C00 },
    /* SHOCKWAVE_RIGHT_SWING */
    { 0x10000, 0xFE00, 0x10000, 0x10000, 0xDC00, 0x11C00 },
    /* SHOCKWAVE_RIGHT_IMPACT */
    { 0x10000, 0xFE00, 0x10000, 0x10000, 0xDC00, 0x11C00 },
    /* SHOCKWAVE_LEFT_RAISE */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0xE400, 0x12000 },
    /* SHOCKWAVE_LEFT_CHARGE */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0xE000, 0x11C00 },
    /* SHOCKWAVE_LEFT_SWING */
    { 0x10000, 0xFE00, 0x10000, 0x10000, 0xDC00, 0x11C00 },
    /* SHOCKWAVE_LEFT_IMPACT */
    { 0x10000, 0xFE00, 0x10000, 0x10000, 0xDC00, 0x11C00 },
};

#define ANGLES(i) (sGreatArmorPoseAngles[i])

const s32 *const sGreatArmorPartAngles[] = {
    [GREAT_ARMOR_POSE_INITIAL] = ANGLES(0),
    [GREAT_ARMOR_POSE_AWAKEN] = ANGLES(1),
    [GREAT_ARMOR_POSE_STEP_TO_RIGHT] = ANGLES(2),
    [GREAT_ARMOR_POSE_STAND_RIGHT] = ANGLES(3),
    [GREAT_ARMOR_POSE_STEP_TO_LEFT] = ANGLES(4),
    [GREAT_ARMOR_POSE_STAND_LEFT] = ANGLES(5),
    [GREAT_ARMOR_POSE_SMASH_RIGHT_RAISE] = ANGLES(10),
    [GREAT_ARMOR_POSE_SMASH_RIGHT_WIND_UP] = ANGLES(11),
    [GREAT_ARMOR_POSE_SMASH_RIGHT_SWING] = ANGLES(12),
    [GREAT_ARMOR_POSE_SMASH_RIGHT_IMPACT] = ANGLES(13),
    [GREAT_ARMOR_POSE_SMASH_LEFT_RAISE] = ANGLES(14),
    [GREAT_ARMOR_POSE_SMASH_LEFT_WIND_UP] = ANGLES(15),
    [GREAT_ARMOR_POSE_SMASH_LEFT_SWING] = ANGLES(16),
    [GREAT_ARMOR_POSE_SMASH_LEFT_IMPACT] = ANGLES(17),
    [GREAT_ARMOR_POSE_GUARD_RIGHT] = ANGLES(18),
    [GREAT_ARMOR_POSE_GUARD_LEFT] = ANGLES(19),
    [GREAT_ARMOR_POSE_SWEEP_RIGHT_RAISE] = ANGLES(20),
    [GREAT_ARMOR_POSE_SWEEP_RIGHT_WIND_UP] = ANGLES(21),
    [GREAT_ARMOR_POSE_SWEEP_RIGHT_SWING] = ANGLES(22),
    [GREAT_ARMOR_POSE_SWEEP_RIGHT_HIT] = ANGLES(23),
    [GREAT_ARMOR_POSE_SWEEP_LEFT_RAISE] = ANGLES(24),
    [GREAT_ARMOR_POSE_SWEEP_LEFT_WIND_UP] = ANGLES(25),
    [GREAT_ARMOR_POSE_SWEEP_LEFT_SWING] = ANGLES(26),
    [GREAT_ARMOR_POSE_SWEEP_LEFT_HIT] = ANGLES(27),
    [GREAT_ARMOR_POSE_SHOCKWAVE_RIGHT_RAISE] = ANGLES(28),
    [GREAT_ARMOR_POSE_SHOCKWAVE_RIGHT_CHARGE] = ANGLES(29),
    [GREAT_ARMOR_POSE_SHOCKWAVE_RIGHT_SWING] = ANGLES(30),
    [GREAT_ARMOR_POSE_SHOCKWAVE_RIGHT_IMPACT] = ANGLES(31),
    [GREAT_ARMOR_POSE_SHOCKWAVE_LEFT_RAISE] = ANGLES(32),
    [GREAT_ARMOR_POSE_SHOCKWAVE_LEFT_CHARGE] = ANGLES(33),
    [GREAT_ARMOR_POSE_SHOCKWAVE_LEFT_SWING] = ANGLES(34),
    [GREAT_ARMOR_POSE_SHOCKWAVE_LEFT_IMPACT] = ANGLES(35),
    [GREAT_ARMOR_POSE_TURN_HOP_TO_LEFT] = ANGLES(6),
    [GREAT_ARMOR_POSE_TURN_LAND_RIGHT] = ANGLES(7),
    [GREAT_ARMOR_POSE_TURN_HOP_TO_RIGHT] = ANGLES(8),
    [GREAT_ARMOR_POSE_TURN_LAND_LEFT] = ANGLES(9),
};

#undef POSE
#undef ANGLES
