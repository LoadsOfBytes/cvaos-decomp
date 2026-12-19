/*
 * Golem body part poses, generated from the ROM.
 * A pose row gives the (x, y) offset in pixels of each of the 11 parts;
 * the rest angles turn parts 1, 3, 4, 5, 8 and 10.
 * Angles use 0x10000 per full turn (ANGLE_360).
 * Indexed by entity->ext.joint.pose in golem.c (EnemyGolemCreate, Golem_UpdatePart).
 */
#include "types.h"
#include "data/enemy_data.h"
#include "constants/joint_poses.h"

const s8 sGolemPoseOffsets[33][11][2] = {
    /* STAND */
    { { 0, -28 }, { 0, -15 }, { 2, -49 }, { 2, -35 }, { -1, -53 }, { 0, -35 },
      { 0, -34 }, { 0, -28 }, { 0, -15 }, { 6, -49 }, { 6, -35 } },
    /* HOP_TO_RIGHT */
    { { 0, -31 }, { 0, -18 }, { 2, -51 }, { 2, -37 }, { -1, -55 }, { 0, -37 },
      { 0, -36 }, { 0, -31 }, { 2, -15 }, { 6, -51 }, { 6, -37 } },
    /* STAND_RIGHT */
    { { 0, -28 }, { -8, -15 }, { 2, -48 }, { 7, -34 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { 6, -17 }, { 6, -48 }, { 1, -34 } },
    /* HOP_TO_LEFT */
    { { 0, -31 }, { 0, -15 }, { 2, -51 }, { 2, -37 }, { -1, -55 }, { 0, -37 },
      { 0, -36 }, { 0, -31 }, { 2, -18 }, { 6, -51 }, { 6, -37 } },
    /* STAND_LEFT */
    { { 0, -28 }, { 4, -17 }, { 2, -48 }, { -3, -34 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { -6, -15 }, { 6, -48 }, { 11, -34 } },
    /* STAND_SHAKE */
    { { 0, -28 }, { 0, -15 }, { 2, -49 }, { 2, -36 }, { -1, -53 }, { 0, -35 },
      { 0, -34 }, { 0, -28 }, { 0, -15 }, { 6, -49 }, { 6, -36 } },
    /* WAKE_MID */
    { { 0, -28 }, { 0, -15 }, { 2, -49 }, { 2, -45 }, { -1, -53 }, { 0, -35 },
      { 0, -34 }, { 0, -28 }, { 0, -15 }, { 6, -49 }, { 6, -45 } },
    /* WAKE_MID_SHAKE */
    { { 0, -27 }, { 0, -15 }, { 2, -48 }, { 2, -44 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { 0, -15 }, { 6, -48 }, { 6, -44 } },
    /* WAKE_LOW */
    { { 0, -16 }, { 0, -15 }, { 2, -34 }, { 2, -30 }, { -1, -38 }, { 0, -20 },
      { 0, -19 }, { 0, -16 }, { 0, -15 }, { 6, -34 }, { 6, -30 } },
    /* WAKE_LOW_SHAKE */
    { { 0, -16 }, { 0, -15 }, { 2, -34 }, { 2, -30 }, { -1, -37 }, { 0, -20 },
      { 0, -19 }, { 0, -16 }, { 0, -15 }, { 6, -34 }, { 6, -30 } },
    /* DORMANT */
    { { 0, -16 }, { 0, -15 }, { 2, -34 }, { 2, -30 }, { -1, -28 }, { 0, -20 },
      { 0, -19 }, { 0, -16 }, { 0, -15 }, { 6, -34 }, { 6, -30 } },
    /* OVERHEAD_RIGHT_RAISE */
    { { 0, -28 }, { -8, -15 }, { 2, -48 }, { 7, -34 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { 6, -17 }, { 6, -48 }, { 1, -34 } },
    /* OVERHEAD_RIGHT_WIND_UP */
    { { 0, -28 }, { -8, -15 }, { 2, -48 }, { 7, -34 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { 6, -17 }, { 6, -48 }, { 1, -34 } },
    /* OVERHEAD_RIGHT_SWING */
    { { -8, -22 }, { -23, -15 }, { -6, -42 }, { -1, -28 }, { -9, -46 }, { -8, -28 },
      { -8, -27 }, { -8, -22 }, { -2, -11 }, { -2, -42 }, { -7, -28 } },
    /* OVERHEAD_RIGHT_SWING_2 */
    { { -16, -16 }, { -32, -15 }, { -14, -36 }, { -9, -22 }, { -17, -40 }, { -16, -22 },
      { -16, -21 }, { -16, -16 }, { -10, -5 }, { -10, -36 }, { -15, -22 } },
    /* OVERHEAD_RIGHT_IMPACT */
    { { -16, -16 }, { -32, -15 }, { -14, -36 }, { -9, -22 }, { -17, -40 }, { -16, -22 },
      { -16, -21 }, { -16, -16 }, { -10, -5 }, { -10, -36 }, { -15, -22 } },
    /* OVERHEAD_LEFT_RAISE */
    { { 0, -30 }, { 6, -17 }, { 4, -48 }, { -3, -32 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { -6, -15 }, { 3, -48 }, { 8, -31 } },
    /* OVERHEAD_LEFT_WIND_UP */
    { { 0, -30 }, { 8, -17 }, { 6, -48 }, { -3, -32 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { -6, -15 }, { 0, -48 }, { 5, -32 } },
    /* OVERHEAD_LEFT_SWING */
    { { -8, -24 }, { -4, -11 }, { -6, -42 }, { -11, -26 }, { -9, -46 }, { -8, -28 },
      { -8, -27 }, { -8, -22 }, { -21, -15 }, { -5, -42 }, { 0, -26 } },
    /* OVERHEAD_LEFT_SWING_2 */
    { { -16, -18 }, { -12, -5 }, { -18, -36 }, { -19, -20 }, { -17, -40 }, { -16, -22 },
      { -16, -21 }, { -16, -16 }, { -30, -15 }, { -10, -36 }, { -5, -20 } },
    /* OVERHEAD_LEFT_IMPACT */
    { { -16, -18 }, { -12, -5 }, { -18, -36 }, { -19, -20 }, { -17, -40 }, { -16, -22 },
      { -16, -21 }, { -16, -16 }, { -30, -15 }, { -10, -36 }, { -5, -20 } },
    /* SMASH_RIGHT_RAISE */
    { { 0, -28 }, { -8, -15 }, { 2, -48 }, { 2, -34 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -29 }, { 6, -17 }, { 6, -48 }, { 1, -34 } },
    /* SMASH_RIGHT_IMPACT */
    { { -3, -31 }, { -8, -15 }, { -1, -51 }, { -1, -37 }, { -4, -55 }, { -3, -37 },
      { -3, -36 }, { -3, -31 }, { 6, -17 }, { 3, -51 }, { -2, -37 } },
    /* SMASH_LEFT_RAISE */
    { { 0, -28 }, { 4, -17 }, { 2, -48 }, { 2, -34 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { -6, -15 }, { 6, -48 }, { 6, -34 } },
    /* SMASH_LEFT_IMPACT */
    { { -3, -31 }, { 4, -17 }, { -1, -51 }, { -1, -37 }, { -4, -55 }, { -3, -37 },
      { -3, -36 }, { -3, -31 }, { -6, -15 }, { 3, -51 }, { 3, -37 } },
    /* JAB_RIGHT_READY */
    { { 0, -28 }, { -8, -15 }, { 2, -48 }, { 7, -34 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { 6, -17 }, { 6, -48 }, { 1, -34 } },
    /* JAB_RIGHT_PUNCH */
    { { 0, -28 }, { -8, -15 }, { 2, -48 }, { 7, -34 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { 6, -17 }, { 6, -48 }, { 1, -34 } },
    /* JAB_RIGHT_SWING */
    { { -16, -16 }, { -32, -15 }, { -14, -36 }, { -9, -22 }, { -17, -40 }, { -16, -22 },
      { -16, -21 }, { -16, -16 }, { -10, -5 }, { -10, -36 }, { -15, -22 } },
    /* JAB_RIGHT_END */
    { { -16, -16 }, { -32, -15 }, { -14, -36 }, { -9, -22 }, { -17, -40 }, { -16, -22 },
      { -16, -21 }, { -16, -16 }, { -10, -5 }, { -10, -36 }, { -15, -22 } },
    /* JAB_LEFT_READY */
    { { 0, -30 }, { 4, -17 }, { 2, -48 }, { -3, -34 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { -6, -15 }, { 6, -48 }, { 11, -34 } },
    /* JAB_LEFT_PUNCH */
    { { 0, -30 }, { 4, -17 }, { 2, -48 }, { -3, -34 }, { -1, -52 }, { 0, -34 },
      { 0, -33 }, { 0, -28 }, { -6, -15 }, { 6, -48 }, { 11, -34 } },
    /* JAB_LEFT_SWING */
    { { -16, -18 }, { -12, -5 }, { -18, -36 }, { -19, -22 }, { -17, -40 }, { -16, -22 },
      { -16, -21 }, { -16, -16 }, { -30, -15 }, { -10, -36 }, { -5, -22 } },
    /* JAB_LEFT_END */
    { { -16, -18 }, { -12, -5 }, { -18, -36 }, { -19, -22 }, { -17, -40 }, { -16, -22 },
      { -16, -21 }, { -16, -16 }, { -30, -15 }, { -10, -36 }, { -5, -22 } },
};

#define POSE(i) ((const u8 *)sGolemPoseOffsets[i])

const u8 *const sGolemPartPoses[] = {
    [GOLEM_POSE_STAND] = POSE(0),
    [GOLEM_POSE_HOP_TO_RIGHT] = POSE(1),
    [GOLEM_POSE_STAND_RIGHT] = POSE(2),
    [GOLEM_POSE_HOP_TO_LEFT] = POSE(3),
    [GOLEM_POSE_STAND_LEFT] = POSE(4),
    [GOLEM_POSE_WAKE_MID] = POSE(6),
    [GOLEM_POSE_WAKE_LOW] = POSE(8),
    [GOLEM_POSE_DORMANT] = POSE(10),
    [GOLEM_POSE_WAKE_LOW_SHAKE] = POSE(9),
    [GOLEM_POSE_WAKE_MID_SHAKE] = POSE(7),
    [GOLEM_POSE_STAND_SHAKE] = POSE(5),
    [GOLEM_POSE_OVERHEAD_RIGHT_RAISE] = POSE(11),
    [GOLEM_POSE_OVERHEAD_RIGHT_WIND_UP] = POSE(12),
    [GOLEM_POSE_OVERHEAD_RIGHT_SWING] = POSE(13),
    [GOLEM_POSE_OVERHEAD_RIGHT_SWING_2] = POSE(14),
    [GOLEM_POSE_OVERHEAD_RIGHT_IMPACT] = POSE(15),
    [GOLEM_POSE_OVERHEAD_LEFT_RAISE] = POSE(16),
    [GOLEM_POSE_OVERHEAD_LEFT_WIND_UP] = POSE(17),
    [GOLEM_POSE_OVERHEAD_LEFT_SWING] = POSE(18),
    [GOLEM_POSE_OVERHEAD_LEFT_SWING_2] = POSE(19),
    [GOLEM_POSE_OVERHEAD_LEFT_IMPACT] = POSE(20),
    [GOLEM_POSE_SMASH_RIGHT_RAISE] = POSE(21),
    [GOLEM_POSE_SMASH_RIGHT_IMPACT] = POSE(22),
    [GOLEM_POSE_SMASH_LEFT_RAISE] = POSE(23),
    [GOLEM_POSE_SMASH_LEFT_IMPACT] = POSE(24),
    [GOLEM_POSE_JAB_RIGHT_READY] = POSE(25),
    [GOLEM_POSE_JAB_RIGHT_PUNCH] = POSE(26),
    [GOLEM_POSE_JAB_RIGHT_SWING] = POSE(27),
    [GOLEM_POSE_JAB_RIGHT_END] = POSE(28),
    [GOLEM_POSE_JAB_LEFT_READY] = POSE(29),
    [GOLEM_POSE_JAB_LEFT_PUNCH] = POSE(30),
    [GOLEM_POSE_JAB_LEFT_SWING] = POSE(31),
    [GOLEM_POSE_JAB_LEFT_END] = POSE(32),
};

const s32 sGolemPoseAngles[27][6] = {
    /* STAND, WAKE_MID, WAKE_LOW, DORMANT, WAKE_LOW_SHAKE, WAKE_MID_SHAKE, STAND_SHAKE */
    { 0x10000, 0x10000, 0x10000, 0x10000, 0x10000, 0x10000 },
    /* HOP_TO_RIGHT */
    { 0x10000, 0x11000, 0x10000, 0x10000, 0x10000, 0x11000 },
    /* STAND_RIGHT */
    { 0x10000, 0x11000, 0x10000, 0x10000, 0xF000, 0x11000 },
    /* HOP_TO_LEFT */
    { 0x10000, 0x11000, 0x10000, 0x10000, 0x10000, 0x11000 },
    /* STAND_LEFT */
    { 0xF000, 0x11000, 0x10000, 0x10000, 0x10000, 0x11000 },
    /* OVERHEAD_RIGHT_RAISE */
    { 0x10000, 0x11800, 0x10400, 0x10400, 0xF000, 0x15000 },
    /* OVERHEAD_RIGHT_WIND_UP */
    { 0x10000, 0x13000, 0x10800, 0x10800, 0xF000, 0x14000 },
    /* OVERHEAD_RIGHT_SWING */
    { 0x10000, 0x11000, 0xE400, 0xE400, 0xC000, 0x13000 },
    /* OVERHEAD_RIGHT_SWING_2 */
    { 0x10000, 0x10000, 0xD800, 0xD800, 0xB000, 0x12000 },
    /* OVERHEAD_RIGHT_IMPACT */
    { 0x10000, 0x10000, 0xD800, 0xD800, 0xB000, 0x12000 },
    /* OVERHEAD_LEFT_RAISE */
    { 0xF000, 0x15000, 0x10400, 0x10400, 0x10000, 0x12000 },
    /* OVERHEAD_LEFT_WIND_UP */
    { 0xF000, 0x14000, 0x10800, 0x10800, 0x10000, 0x13000 },
    /* OVERHEAD_LEFT_SWING */
    { 0xC000, 0x13000, 0xE400, 0xE400, 0x10000, 0x12000 },
    /* OVERHEAD_LEFT_SWING_2 */
    { 0xB000, 0x12000, 0xD800, 0xD800, 0x10000, 0x11000 },
    /* OVERHEAD_LEFT_IMPACT */
    { 0xB000, 0x12000, 0xD800, 0xD800, 0x10000, 0x11000 },
    /* SMASH_RIGHT_RAISE */
    { 0x10000, 0x11000, 0xF000, 0xF000, 0xC000, 0x11000 },
    /* SMASH_RIGHT_IMPACT */
    { 0x10000, 0x11000, 0x10800, 0x10800, 0x12000, 0x11000 },
    /* SMASH_LEFT_RAISE */
    { 0xC000, 0x11000, 0xF000, 0xF000, 0x10000, 0x11000 },
    /* SMASH_LEFT_IMPACT */
    { 0x13000, 0x11000, 0x10800, 0x10800, 0x10000, 0x11000 },
    /* JAB_RIGHT_READY */
    { 0x10000, 0x11000, 0x10000, 0x10000, 0xF000, 0x19000 },
    /* JAB_RIGHT_PUNCH */
    { 0x10000, 0x11000, 0x10000, 0x10000, 0xF000, 0x21000 },
    /* JAB_RIGHT_SWING */
    { 0x10000, 0x12000, 0x10000, 0x10000, 0xB000, 0x15000 },
    /* JAB_RIGHT_END */
    { 0x10000, 0x12000, 0x10000, 0x10000, 0xB000, 0x19000 },
    /* JAB_LEFT_READY */
    { 0xF000, 0x19000, 0x10000, 0x10000, 0x10000, 0x11000 },
    /* JAB_LEFT_PUNCH */
    { 0xF000, 0x21000, 0x10000, 0x10000, 0x10000, 0x11000 },
    /* JAB_LEFT_SWING */
    { 0xB000, 0x15000, 0x10000, 0x10000, 0x10000, 0x12000 },
    /* JAB_LEFT_END */
    { 0xB000, 0x19000, 0x10000, 0x10000, 0x10000, 0x12000 },
};

#define ANGLES(i) (sGolemPoseAngles[i])

const s32 *const sGolemPartAngles[] = {
    [GOLEM_POSE_STAND] = ANGLES(0),
    [GOLEM_POSE_HOP_TO_RIGHT] = ANGLES(1),
    [GOLEM_POSE_STAND_RIGHT] = ANGLES(2),
    [GOLEM_POSE_HOP_TO_LEFT] = ANGLES(3),
    [GOLEM_POSE_STAND_LEFT] = ANGLES(4),
    [GOLEM_POSE_WAKE_MID] = ANGLES(0),
    [GOLEM_POSE_WAKE_LOW] = ANGLES(0),
    [GOLEM_POSE_DORMANT] = ANGLES(0),
    [GOLEM_POSE_WAKE_LOW_SHAKE] = ANGLES(0),
    [GOLEM_POSE_WAKE_MID_SHAKE] = ANGLES(0),
    [GOLEM_POSE_STAND_SHAKE] = ANGLES(0),
    [GOLEM_POSE_OVERHEAD_RIGHT_RAISE] = ANGLES(5),
    [GOLEM_POSE_OVERHEAD_RIGHT_WIND_UP] = ANGLES(6),
    [GOLEM_POSE_OVERHEAD_RIGHT_SWING] = ANGLES(7),
    [GOLEM_POSE_OVERHEAD_RIGHT_SWING_2] = ANGLES(8),
    [GOLEM_POSE_OVERHEAD_RIGHT_IMPACT] = ANGLES(9),
    [GOLEM_POSE_OVERHEAD_LEFT_RAISE] = ANGLES(10),
    [GOLEM_POSE_OVERHEAD_LEFT_WIND_UP] = ANGLES(11),
    [GOLEM_POSE_OVERHEAD_LEFT_SWING] = ANGLES(12),
    [GOLEM_POSE_OVERHEAD_LEFT_SWING_2] = ANGLES(13),
    [GOLEM_POSE_OVERHEAD_LEFT_IMPACT] = ANGLES(14),
    [GOLEM_POSE_SMASH_RIGHT_RAISE] = ANGLES(15),
    [GOLEM_POSE_SMASH_RIGHT_IMPACT] = ANGLES(16),
    [GOLEM_POSE_SMASH_LEFT_RAISE] = ANGLES(17),
    [GOLEM_POSE_SMASH_LEFT_IMPACT] = ANGLES(18),
    [GOLEM_POSE_JAB_RIGHT_READY] = ANGLES(19),
    [GOLEM_POSE_JAB_RIGHT_PUNCH] = ANGLES(20),
    [GOLEM_POSE_JAB_RIGHT_SWING] = ANGLES(21),
    [GOLEM_POSE_JAB_RIGHT_END] = ANGLES(22),
    [GOLEM_POSE_JAB_LEFT_READY] = ANGLES(23),
    [GOLEM_POSE_JAB_LEFT_PUNCH] = ANGLES(24),
    [GOLEM_POSE_JAB_LEFT_SWING] = ANGLES(25),
    [GOLEM_POSE_JAB_LEFT_END] = ANGLES(26),
};

#undef POSE
#undef ANGLES
