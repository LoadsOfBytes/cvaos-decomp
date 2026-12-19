/*
 * BigGolem body part poses, generated from the ROM.
 * A pose row gives the (x, y) offset in pixels of each of the 14 parts;
 * the rest angles turn parts 5 and 12.
 * Angles use 0x10000 per full turn (ANGLE_360).
 * Indexed by entity->ext.joint.pose in big_golem.c (EnemyBigGolemCreate, BigGolem_UpdatePart).
 */
#include "types.h"
#include "data/enemy_data.h"
#include "constants/joint_poses.h"

const s16 sBigGolemPoseOffsets[1][14][2] = {
    /* all poses */
    { { 10, -5 }, { 6, -74 }, { 8, -53 }, { 6, -74 }, { 2, -80 }, { -26, -124 }, { 10, -5 },
      { 6, -74 }, { 8, -53 }, { -9, -111 }, { -9, -78 }, { -9, -94 }, { -9, -71 }, { -9, -27 } },
};

#define POSE(i) (sBigGolemPoseOffsets[i][0])

/* Only the first 22 poses have an entry; the code also indexes it with the
 * later ones, which read the angle rows below as pointers. */
const s16 *const sBigGolemPartPoses[] = {
    [BIG_GOLEM_POSE_INITIAL] = POSE(0),
    [BIG_GOLEM_POSE_UNUSED_1] = POSE(0),
    [BIG_GOLEM_POSE_LEAN_RIGHT] = POSE(0),
    [BIG_GOLEM_POSE_STAND_RIGHT] = POSE(0),
    [BIG_GOLEM_POSE_LEAN_LEFT] = POSE(0),
    [BIG_GOLEM_POSE_STAND_LEFT] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_A_READY] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_A_LIFT] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_A_STRIKE] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_A_EXTEND] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_B_READY] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_B_LIFT] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_B_STRIKE] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_B_EXTEND] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_A_LOW_READY] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_A_LOW_LIFT] = POSE(0),
    [BIG_GOLEM_POSE_UNUSED_16] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_A_LOW_EXTEND] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_B_LOW_READY] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_B_LOW_LIFT] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_B_LOW_STRIKE] = POSE(0),
    [BIG_GOLEM_POSE_PUNCH_B_LOW_EXTEND] = POSE(0),
};

const s32 sBigGolemPoseAngles[29][2] = {
    /* INITIAL, UNUSED_1 */
    { 0x10000, 0x11000 },
    /* LEAN_RIGHT */
    { 0x10800, 0x13800 },
    /* STAND_RIGHT */
    { 0x10000, 0x15000 },
    /* LEAN_LEFT */
    { 0x10800, 0xF800 },
    /* STAND_LEFT */
    { 0x11000, 0xE000 },
    /* PUNCH_A_READY */
    { 0x10800, 0x13800 },
    /* PUNCH_A_LIFT */
    { 0x11800, 0x13800 },
    /* PUNCH_A_STRIKE */
    { 0x10800, 0x13400 },
    /* PUNCH_A_EXTEND */
    { 0x10800, 0x13800 },
    /* PUNCH_B_READY */
    { 0x10800, 0x13800 },
    /* PUNCH_B_LIFT */
    { 0x11800, 0x13800 },
    /* PUNCH_B_STRIKE */
    { 0x10800, 0x13400 },
    /* PUNCH_B_EXTEND */
    { 0x10800, 0x13800 },
    /* PUNCH_A_LOW_READY */
    { 0x10800, 0x15200 },
    /* PUNCH_A_LOW_LIFT */
    { 0x11800, 0x15200 },
    /* UNUSED_16 */
    { 0x10800, 0x15200 },
    /* PUNCH_A_LOW_EXTEND */
    { 0x10800, 0x15000 },
    /* PUNCH_B_LOW_READY */
    { 0x10800, 0x15200 },
    /* PUNCH_B_LOW_LIFT */
    { 0x11800, 0x15200 },
    /* PUNCH_B_LOW_STRIKE */
    { 0x10800, 0x15200 },
    /* PUNCH_B_LOW_EXTEND */
    { 0x10800, 0x15000 },
    /* THROW_A_READY */
    { 0x11000, 0x17C00 },
    /* THROW_A_LIFT */
    { 0x11800, 0x17C00 },
    /* THROW_A_PREPARE */
    { 0x12000, 0x15000 },
    /* THROW_A_SWING */
    { 0x12000, 0x15000 },
    /* THROW_B_READY */
    { 0x11000, 0x17C00 },
    /* THROW_B_LIFT */
    { 0x11800, 0x17C00 },
    /* THROW_B_PREPARE */
    { 0x12000, 0x15000 },
    /* THROW_B_SWING */
    { 0x12000, 0x15000 },
};

#define ANGLES(i) (sBigGolemPoseAngles[i])

const s32 *const sBigGolemPartAngles[] = {
    [BIG_GOLEM_POSE_INITIAL] = ANGLES(0),
    [BIG_GOLEM_POSE_UNUSED_1] = ANGLES(0),
    [BIG_GOLEM_POSE_LEAN_RIGHT] = ANGLES(1),
    [BIG_GOLEM_POSE_STAND_RIGHT] = ANGLES(2),
    [BIG_GOLEM_POSE_LEAN_LEFT] = ANGLES(3),
    [BIG_GOLEM_POSE_STAND_LEFT] = ANGLES(4),
    [BIG_GOLEM_POSE_PUNCH_A_READY] = ANGLES(5),
    [BIG_GOLEM_POSE_PUNCH_A_LIFT] = ANGLES(6),
    [BIG_GOLEM_POSE_PUNCH_A_STRIKE] = ANGLES(7),
    [BIG_GOLEM_POSE_PUNCH_A_EXTEND] = ANGLES(8),
    [BIG_GOLEM_POSE_PUNCH_B_READY] = ANGLES(9),
    [BIG_GOLEM_POSE_PUNCH_B_LIFT] = ANGLES(10),
    [BIG_GOLEM_POSE_PUNCH_B_STRIKE] = ANGLES(11),
    [BIG_GOLEM_POSE_PUNCH_B_EXTEND] = ANGLES(12),
    [BIG_GOLEM_POSE_PUNCH_A_LOW_READY] = ANGLES(13),
    [BIG_GOLEM_POSE_PUNCH_A_LOW_LIFT] = ANGLES(14),
    [BIG_GOLEM_POSE_UNUSED_16] = ANGLES(15),
    [BIG_GOLEM_POSE_PUNCH_A_LOW_EXTEND] = ANGLES(16),
    [BIG_GOLEM_POSE_PUNCH_B_LOW_READY] = ANGLES(17),
    [BIG_GOLEM_POSE_PUNCH_B_LOW_LIFT] = ANGLES(18),
    [BIG_GOLEM_POSE_PUNCH_B_LOW_STRIKE] = ANGLES(19),
    [BIG_GOLEM_POSE_PUNCH_B_LOW_EXTEND] = ANGLES(20),
    [BIG_GOLEM_POSE_THROW_A_READY] = ANGLES(21),
    [BIG_GOLEM_POSE_THROW_A_LIFT] = ANGLES(22),
    [BIG_GOLEM_POSE_THROW_A_PREPARE] = ANGLES(23),
    [BIG_GOLEM_POSE_THROW_A_SWING] = ANGLES(24),
    [BIG_GOLEM_POSE_THROW_B_READY] = ANGLES(25),
    [BIG_GOLEM_POSE_THROW_B_LIFT] = ANGLES(26),
    [BIG_GOLEM_POSE_THROW_B_PREPARE] = ANGLES(27),
    [BIG_GOLEM_POSE_THROW_B_SWING] = ANGLES(28),
};

#undef POSE
#undef ANGLES
