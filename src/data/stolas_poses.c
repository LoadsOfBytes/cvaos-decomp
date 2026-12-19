/*
 * Stolas body part poses, generated from the ROM.
 * A pose row gives the (x, y) offset in pixels of each of the 6 parts;
 * the rest angles turn parts 2 and 5.
 * Angles use 0x10000 per full turn (ANGLE_360).
 * Indexed by entity->ext.joint.pose in stolas.c (EnemyStolasCreate, Stolas_InterpolateJoint).
 */
#include "types.h"
#include "data/enemy_data.h"
#include "constants/joint_poses.h"

const s8 sStolasPoseOffsets[1][6][2] = {
    /* all poses */
    { { 2, -32 }, { 2, -24 }, { 2, -14 }, { 8, -31 }, { 8, -23 }, { 8, -13 } },
};

#define POSE(i) ((const u8 *)sStolasPoseOffsets[i])

const u8 *const sStolasPartPoses[] = {
    [STOLAS_POSE_UNUSED_0] = POSE(0),
    [STOLAS_POSE_STEP_A_START] = POSE(0),
    [STOLAS_POSE_STEP_A] = POSE(0),
    [STOLAS_POSE_STEP_A_SETTLE] = POSE(0),
    [STOLAS_POSE_STEP_B_START] = POSE(0),
    [STOLAS_POSE_STEP_B] = POSE(0),
    [STOLAS_POSE_STEP_B_SETTLE] = POSE(0),
    [STOLAS_POSE_LUNGE] = POSE(0),
};

const s32 sStolasPoseAngles[8][2] = {
    /* UNUSED_0 */
    { 0xC000, 0xC000 },
    /* STEP_A_START */
    { 0xA000, 0xB000 },
    /* STEP_A */
    { 0xB400, 0xB000 },
    /* STEP_A_SETTLE */
    { 0xB800, 0xB000 },
    /* STEP_B_START */
    { 0xB000, 0xA000 },
    /* STEP_B */
    { 0xB000, 0xB400 },
    /* STEP_B_SETTLE */
    { 0xB000, 0xB800 },
    /* LUNGE */
    { 0x10800, 0xB000 },
};

#define ANGLES(i) (sStolasPoseAngles[i])

const s32 *const sStolasPartAngles[] = {
    [STOLAS_POSE_UNUSED_0] = ANGLES(0),
    [STOLAS_POSE_STEP_A_START] = ANGLES(1),
    [STOLAS_POSE_STEP_A] = ANGLES(2),
    [STOLAS_POSE_STEP_A_SETTLE] = ANGLES(3),
    [STOLAS_POSE_STEP_B_START] = ANGLES(4),
    [STOLAS_POSE_STEP_B] = ANGLES(5),
    [STOLAS_POSE_STEP_B_SETTLE] = ANGLES(6),
    [STOLAS_POSE_LUNGE] = ANGLES(7),
};

#undef POSE
#undef ANGLES
