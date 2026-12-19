/*
 * Devil body part poses, generated from the ROM.
 * A pose row gives the (x, y) offset in pixels of each of the 8 parts;
 * one rest angle per part.
 * Angles use 0x10000 per full turn (ANGLE_360).
 * Indexed by entity->ext.joint.pose in devil.c (EnemyDevilCreate, Devil_UpdatePart).
 */
#include "types.h"
#include "data/enemy_data.h"
#include "constants/joint_poses.h"

const s8 sDevilPoseOffsets[1][8][2] = {
    /* all poses */
    { { 8, -57 }, { 16, -51 }, { 18, -48 }, { 19, -37 },
      { -8, -57 }, { -16, -51 }, { -18, -48 }, { -19, -37 } },
};

#define POSE(i) (sDevilPoseOffsets[i][0])

const s8 *const sDevilPartPoses[] = {
    [DEVIL_POSE_THROW_WIND_UP] = POSE(0),
    [DEVIL_POSE_WINGS_DOWN] = POSE(0),
    [DEVIL_POSE_WINGS_UP] = POSE(0),
    [DEVIL_POSE_RELEASE] = POSE(0),
    [DEVIL_POSE_BREATH_WIND_UP] = POSE(0),
};

const s32 sDevilPoseAngles[5][8] = {
    /* THROW_WIND_UP */
    { 0x11000, 0x10000, 0x10000, 0x15000, 0xF000, 0x10000, 0x10000, 0xD000 },
    /* WINGS_DOWN */
    { 0xF000, 0x10000, 0x10000, 0x10000, 0x11000, 0x10000, 0x10000, 0x10000 },
    /* WINGS_UP */
    { 0x11000, 0x10000, 0x10000, 0x10000, 0xF000, 0x10000, 0x10000, 0x10000 },
    /* RELEASE */
    { 0xE000, 0x10000, 0x10000, 0xC000, 0x12000, 0x10000, 0x10000, 0x14000 },
    /* BREATH_WIND_UP */
    { 0xE000, 0x10000, 0x10000, 0x13000, 0x12000, 0x10000, 0x10000, 0xD000 },
};

#define ANGLES(i) (sDevilPoseAngles[i])

const s32 *const sDevilPartAngles[] = {
    [DEVIL_POSE_THROW_WIND_UP] = ANGLES(0),
    [DEVIL_POSE_WINGS_DOWN] = ANGLES(1),
    [DEVIL_POSE_WINGS_UP] = ANGLES(2),
    [DEVIL_POSE_RELEASE] = ANGLES(3),
    [DEVIL_POSE_BREATH_WIND_UP] = ANGLES(4),
};

#undef POSE
#undef ANGLES
