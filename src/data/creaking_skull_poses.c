/*
 * CreakingSkull body part poses, generated from the ROM.
 * A pose row gives the (x, y) offset in pixels of each of the 13 parts;
 * the rest angle turns part 2.
 * Angles use 0x10000 per full turn (ANGLE_360).
 * Indexed by entity->ext.joint.pose in creaking_skull.c (EnemyCreakingSkullCreate, CreakingSkull_InterpolateJoint).
 */
#include "types.h"
#include "data/enemy_data.h"
#include "constants/joint_poses.h"

const s8 sCreakingSkullPoseOffsets[29][13][2] = {
    /* IDLE_0 */
    { { -13, -31 }, { -41, -30 }, { -69, -31 }, { 22, -25 }, { 6, -32 }, { 10, -34 }, { 6, -32 },
      { -11, -39 }, { -26, -44 }, { -26, -44 }, { 12, -36 }, { -6, -31 }, { -35, -31 } },
    /* IDLE_1 */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 6, -30 }, { 10, -32 }, { 6, -30 },
      { -11, -37 }, { -26, -44 }, { -26, -44 }, { 12, -35 }, { -6, -31 }, { -35, -31 } },
    /* IDLE_2 */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 6, -30 }, { 10, -32 }, { 6, -30 },
      { -11, -37 }, { -26, -42 }, { -26, -42 }, { 12, -35 }, { -6, -31 }, { -35, -31 } },
    /* IDLE_3 */
    { { -13, -31 }, { -41, -30 }, { -69, -31 }, { 22, -25 }, { 6, -32 }, { 10, -34 }, { 6, -32 },
      { -11, -39 }, { -26, -42 }, { -26, -42 }, { 12, -36 }, { -6, -31 }, { -35, -31 } },
    /* STRIDE_MID */
    { { -13, -31 }, { -41, -30 }, { -69, -31 }, { 22, -25 }, { 7, -32 }, { 10, -34 }, { 5, -32 },
      { -11, -39 }, { -26, -44 }, { -26, -44 }, { 11, -36 }, { -7, -31 }, { -35, -31 } },
    /* STAND_A */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 6, -30 }, { 10, -32 }, { 6, -30 },
      { -11, -37 }, { -26, -42 }, { -26, -42 }, { 12, -34 }, { -6, -29 }, { -35, -29 } },
    /* STRIDE_START */
    { { -13, -31 }, { -41, -30 }, { -69, -31 }, { 22, -25 }, { 7, -32 }, { 10, -34 }, { 5, -32 },
      { -11, -39 }, { -26, -42 }, { -26, -42 }, { 11, -36 }, { -7, -31 }, { -35, -31 } },
    /* STRIDE_END_A */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 6, -30 }, { 10, -32 }, { 6, -30 },
      { -11, -37 }, { -26, -44 }, { -26, -44 }, { 12, -34 }, { -6, -29 }, { -35, -29 } },
    /* SMASH_A_READY */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 6, -30 }, { 10, -32 }, { 6, -30 },
      { -11, -37 }, { -26, -43 }, { -24, -39 }, { 12, -34 }, { -6, -29 }, { -35, -29 } },
    /* SMASH_A_LIFT */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 6, -30 }, { 10, -32 }, { 6, -30 },
      { -11, -37 }, { -26, -44 }, { -24, -38 }, { 12, -34 }, { -6, -29 }, { -35, -29 } },
    /* SMASH_A_SWING */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 6, -30 }, { 10, -32 }, { 6, -30 },
      { -11, -37 }, { -26, -42 }, { -26, -42 }, { 12, -34 }, { -6, -29 }, { -35, -29 } },
    /* SMASH_A_HIT */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 6, -30 }, { 10, -32 }, { 6, -30 },
      { -11, -37 }, { -26, -45 }, { -26, -44 }, { 12, -34 }, { -6, -29 }, { -35, -29 } },
    /* UNUSED_6 */
    { { -13, -31 }, { -41, -30 }, { -69, -31 }, { 22, -25 }, { 7, -32 }, { 10, -34 }, { 5, -32 },
      { -11, -39 }, { -26, -44 }, { -26, -44 }, { 11, -36 }, { -7, -31 }, { -35, -31 } },
    /* STAND_B */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 8, -30 }, { 10, -32 }, { 4, -30 },
      { -11, -37 }, { -26, -42 }, { -26, -42 }, { 10, -34 }, { -8, -29 }, { -35, -29 } },
    /* UNUSED_11 */
    { { -13, -31 }, { -41, -30 }, { -69, -31 }, { 22, -25 }, { 7, -32 }, { 10, -34 }, { 5, -32 },
      { -11, -39 }, { -26, -42 }, { -26, -42 }, { 11, -36 }, { -7, -31 }, { -35, -31 } },
    /* STRIDE_END_B */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 8, -30 }, { 10, -32 }, { 4, -30 },
      { -11, -37 }, { -26, -44 }, { -26, -44 }, { 10, -34 }, { -8, -29 }, { -35, -29 } },
    /* STEP_MID */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 7, -30 }, { 10, -32 }, { 5, -30 },
      { -11, -37 }, { -26, -42 }, { -26, -42 }, { 11, -37 }, { -7, -32 }, { -35, -29 } },
    /* SMASH_B_READY */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 8, -30 }, { 10, -32 }, { 4, -30 },
      { -11, -37 }, { -26, -43 }, { -24, -39 }, { 10, -34 }, { -8, -29 }, { -35, -29 } },
    /* SMASH_B_LIFT */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 8, -30 }, { 10, -32 }, { 4, -30 },
      { -11, -37 }, { -26, -44 }, { -24, -38 }, { 10, -34 }, { -8, -29 }, { -35, -29 } },
    /* SMASH_B_SWING */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 8, -30 }, { 10, -32 }, { 4, -30 },
      { -11, -37 }, { -26, -42 }, { -26, -42 }, { 10, -34 }, { -8, -29 }, { -35, -29 } },
    /* SMASH_B_HIT */
    { { -13, -29 }, { -41, -28 }, { -69, -29 }, { 22, -25 }, { 8, -30 }, { 10, -32 }, { 4, -30 },
      { -11, -37 }, { -26, -45 }, { -26, -44 }, { 10, -34 }, { -8, -29 }, { -35, -29 } },
    /* SPIT_A_LIFT */
    { { -13, -25 }, { -41, -24 }, { -69, -25 }, { 22, -25 }, { 8, -26 }, { 10, -28 }, { 4, -26 },
      { -11, -33 }, { -26, -36 }, { -26, -36 }, { 12, -34 }, { -6, -29 }, { -35, -29 } },
    /* SPIT_A_READY */
    { { -13, -25 }, { -41, -24 }, { -69, -25 }, { 22, -25 }, { 8, -26 }, { 10, -28 }, { 4, -26 },
      { -11, -33 }, { -26, -42 }, { -26, -42 }, { 12, -34 }, { -6, -29 }, { -35, -29 } },
    /* SPIT_A_OPEN */
    { { -13, -25 }, { -41, -24 }, { -69, -25 }, { 22, -25 }, { 8, -26 }, { 10, -28 }, { 4, -26 },
      { -11, -33 }, { -26, -39 }, { -24, -34 }, { 12, -34 }, { -6, -29 }, { -35, -29 } },
    /* SPIT_A_BREATH */
    { { -13, -25 }, { -41, -24 }, { -69, -25 }, { 22, -25 }, { 8, -26 }, { 10, -28 }, { 4, -26 },
      { -11, -33 }, { -24, -39 }, { -22, -34 }, { 12, -34 }, { -6, -29 }, { -35, -29 } },
    /* SPIT_B_LIFT */
    { { -13, -25 }, { -41, -24 }, { -69, -25 }, { 22, -25 }, { 8, -26 }, { 10, -28 }, { 4, -26 },
      { -11, -33 }, { -26, -36 }, { -26, -36 }, { 10, -34 }, { -8, -29 }, { -35, -29 } },
    /* SPIT_B_READY */
    { { -13, -25 }, { -41, -24 }, { -69, -25 }, { 22, -25 }, { 8, -26 }, { 10, -28 }, { 4, -26 },
      { -11, -33 }, { -26, -42 }, { -26, -42 }, { 10, -34 }, { -8, -29 }, { -35, -29 } },
    /* SPIT_B_OPEN */
    { { -13, -25 }, { -41, -24 }, { -69, -25 }, { 22, -25 }, { 8, -26 }, { 10, -28 }, { 4, -26 },
      { -11, -33 }, { -26, -39 }, { -24, -34 }, { 10, -34 }, { -8, -29 }, { -35, -29 } },
    /* SPIT_B_BREATH */
    { { -13, -25 }, { -41, -24 }, { -69, -25 }, { 22, -25 }, { 8, -26 }, { 10, -28 }, { 4, -26 },
      { -11, -33 }, { -24, -39 }, { -22, -34 }, { 10, -34 }, { -8, -29 }, { -35, -29 } },
};

#define POSE(i) ((const u8 *)sCreakingSkullPoseOffsets[i])

const u8 *const sCreakingSkullPartPoses[] = {
    [CREAKING_SKULL_POSE_IDLE_0] = POSE(0),
    [CREAKING_SKULL_POSE_IDLE_1] = POSE(1),
    [CREAKING_SKULL_POSE_IDLE_2] = POSE(2),
    [CREAKING_SKULL_POSE_IDLE_3] = POSE(3),
    [CREAKING_SKULL_POSE_STRIDE_MID] = POSE(4),
    [CREAKING_SKULL_POSE_STAND_A] = POSE(5),
    [CREAKING_SKULL_POSE_UNUSED_6] = POSE(12),
    [CREAKING_SKULL_POSE_STAND_B] = POSE(13),
    [CREAKING_SKULL_POSE_STEP_MID] = POSE(16),
    [CREAKING_SKULL_POSE_STRIDE_START] = POSE(6),
    [CREAKING_SKULL_POSE_STRIDE_END_A] = POSE(7),
    [CREAKING_SKULL_POSE_UNUSED_11] = POSE(14),
    [CREAKING_SKULL_POSE_STRIDE_END_B] = POSE(15),
    [CREAKING_SKULL_POSE_SMASH_A_READY] = POSE(8),
    [CREAKING_SKULL_POSE_SMASH_A_LIFT] = POSE(9),
    [CREAKING_SKULL_POSE_SMASH_A_SWING] = POSE(10),
    [CREAKING_SKULL_POSE_SMASH_A_HIT] = POSE(11),
    [CREAKING_SKULL_POSE_SMASH_B_READY] = POSE(17),
    [CREAKING_SKULL_POSE_SMASH_B_LIFT] = POSE(18),
    [CREAKING_SKULL_POSE_SMASH_B_SWING] = POSE(19),
    [CREAKING_SKULL_POSE_SMASH_B_HIT] = POSE(20),
    [CREAKING_SKULL_POSE_SPIT_A_LIFT] = POSE(21),
    [CREAKING_SKULL_POSE_SPIT_A_READY] = POSE(22),
    [CREAKING_SKULL_POSE_SPIT_A_OPEN] = POSE(23),
    [CREAKING_SKULL_POSE_SPIT_A_BREATH] = POSE(24),
    [CREAKING_SKULL_POSE_SPIT_B_LIFT] = POSE(25),
    [CREAKING_SKULL_POSE_SPIT_B_READY] = POSE(26),
    [CREAKING_SKULL_POSE_SPIT_B_OPEN] = POSE(27),
    [CREAKING_SKULL_POSE_SPIT_B_BREATH] = POSE(28),
};

const s32 sCreakingSkullPoseAngles[25][1] = {
    /* IDLE_0 */
    { 0x15000 },
    /* IDLE_1 */
    { 0x14E00 },
    /* IDLE_2 */
    { 0x15000 },
    /* IDLE_3 */
    { 0x15200 },
    /* STRIDE_MID */
    { 0x17000 },
    /* STAND_A */
    { 0x15000 },
    /* STRIDE_START */
    { 0x17000 },
    /* STRIDE_END_A */
    { 0x15000 },
    /* UNUSED_6 */
    { 0x15800 },
    /* STAND_B */
    { 0x15000 },
    /* STEP_MID */
    { 0x15800 },
    /* UNUSED_11 */
    { 0x15800 },
    /* STRIDE_END_B */
    { 0x15000 },
    /* SMASH_A_READY */
    { 0x17000 },
    /* SMASH_A_LIFT */
    { 0x17400 },
    /* SMASH_A_SWING */
    { 0x10000 },
    /* SMASH_A_HIT */
    { 0x10400 },
    /* SMASH_B_READY */
    { 0x17000 },
    /* SMASH_B_LIFT */
    { 0x17400 },
    /* SMASH_B_SWING */
    { 0x10000 },
    /* SMASH_B_HIT */
    { 0x10400 },
    /* SPIT_A_LIFT, SPIT_A_READY */
    { 0x15000 },
    /* SPIT_A_OPEN, SPIT_A_BREATH */
    { 0x15000 },
    /* SPIT_B_LIFT, SPIT_B_READY */
    { 0x15000 },
    /* SPIT_B_OPEN, SPIT_B_BREATH */
    { 0x15000 },
};

#define ANGLES(i) (sCreakingSkullPoseAngles[i])

const s32 *const sCreakingSkullPartAngles[] = {
    [CREAKING_SKULL_POSE_IDLE_0] = ANGLES(0),
    [CREAKING_SKULL_POSE_IDLE_1] = ANGLES(1),
    [CREAKING_SKULL_POSE_IDLE_2] = ANGLES(2),
    [CREAKING_SKULL_POSE_IDLE_3] = ANGLES(3),
    [CREAKING_SKULL_POSE_STRIDE_MID] = ANGLES(4),
    [CREAKING_SKULL_POSE_STAND_A] = ANGLES(5),
    [CREAKING_SKULL_POSE_UNUSED_6] = ANGLES(8),
    [CREAKING_SKULL_POSE_STAND_B] = ANGLES(9),
    [CREAKING_SKULL_POSE_STEP_MID] = ANGLES(10),
    [CREAKING_SKULL_POSE_STRIDE_START] = ANGLES(6),
    [CREAKING_SKULL_POSE_STRIDE_END_A] = ANGLES(7),
    [CREAKING_SKULL_POSE_UNUSED_11] = ANGLES(11),
    [CREAKING_SKULL_POSE_STRIDE_END_B] = ANGLES(12),
    [CREAKING_SKULL_POSE_SMASH_A_READY] = ANGLES(13),
    [CREAKING_SKULL_POSE_SMASH_A_LIFT] = ANGLES(14),
    [CREAKING_SKULL_POSE_SMASH_A_SWING] = ANGLES(15),
    [CREAKING_SKULL_POSE_SMASH_A_HIT] = ANGLES(16),
    [CREAKING_SKULL_POSE_SMASH_B_READY] = ANGLES(17),
    [CREAKING_SKULL_POSE_SMASH_B_LIFT] = ANGLES(18),
    [CREAKING_SKULL_POSE_SMASH_B_SWING] = ANGLES(19),
    [CREAKING_SKULL_POSE_SMASH_B_HIT] = ANGLES(20),
    [CREAKING_SKULL_POSE_SPIT_A_LIFT] = ANGLES(21),
    [CREAKING_SKULL_POSE_SPIT_A_READY] = ANGLES(21),
    [CREAKING_SKULL_POSE_SPIT_A_OPEN] = ANGLES(22),
    [CREAKING_SKULL_POSE_SPIT_A_BREATH] = ANGLES(22),
    [CREAKING_SKULL_POSE_SPIT_B_LIFT] = ANGLES(23),
    [CREAKING_SKULL_POSE_SPIT_B_READY] = ANGLES(23),
    [CREAKING_SKULL_POSE_SPIT_B_OPEN] = ANGLES(24),
    [CREAKING_SKULL_POSE_SPIT_B_BREATH] = ANGLES(24),
};

#undef POSE
#undef ANGLES
