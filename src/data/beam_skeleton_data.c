/*
 * Beam Skeleton walk profile and death pieces, generated from the ROM.
 */
#include "types.h"
#include "data/enemy_data.h"

/* Walk profile: sample count, top, bottom, half width, samples (one used). */
const s16 sBeamSkeletonWalkProfile[] = {
    1, -0x1E, -1, 8, -0xF, -0x900, -0xE6, 0x1BF0, -0xB02,
};

/* One byte between the profile and the death pieces; nothing reads it. */
const u8 sBeamSkeletonUnusedByte[] = {
    0x1A,
};

/* { x, y, frame, velocity x, velocity y, timer } of the seven death pieces. */
const s8 sBeamSkeletonDeathPieceOffsets[][6] = {
    { 0, -8, 0x1E, 0x14, 0x32, 0x3C },
    { 0, -6, 0x1B, 0x10, 0x31, 0x26 },
    { 0, -4, 0x18, 0x11, 0x30, 0x17 },
    { 4, -6, 0x1A, 0xC, 0x38, 0x2B },
    { 4, -3, 0x19, 0x12, 0x33, 0x28 },
    { -4, -6, 0x1D, 0x18, 0x32, 0x21 },
    { -4, -3, 0x1C, 0xC, 0x28, 0x1A },
};
