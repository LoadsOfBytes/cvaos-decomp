/*
 * Peeping Eye animation steps, generated from the ROM.
 * Each step is a (frame, duration) pair; a single 0xFF byte ends a list.
 */
#include "types.h"
#include "data/enemy_data.h"

/* Eye opening (PEEPING_EYE_MOVE_OPEN). */
const u8 sPeepingEyeMoveSteps[] = {
    3, 2,  2, 2,  1, 2,  0, 4,  1, 2,  2, 2,  3, 2,  2, 2,  1, 2,  0, 20,
    0xFF,
};

/* Animation sets of the flying eye, chosen by entity->ext.peepingEyeBody.animSet. */
const u8 sPeepingEyeIdleSteps[] = {
    0, 96,  1, 4,  2, 4,  3, 6,  2, 4,  1, 4,  0, 20,
    0xFF,
};

const u8 sPeepingEyeHitSteps[] = {
    8, 2,  7, 2,  6, 2,  4, 2,  5, 2,  0, 2,
    8, 2,  7, 2,  6, 2,  4, 2,  5, 2,  0, 2,
    8, 6,  7, 20,  8, 7,  0, 20,
    0xFF,
};

/* Target below the eye (direction 0x2000-0x6000). */
const u8 sPeepingEyeLookDownSteps[] = {
    10, 96,  0, 20,
    0xFF,
};

/* Target above the eye (direction 0xA000-0xE000). */
const u8 sPeepingEyeLookUpSteps[] = {
    9, 96,  0, 20,
    0xFF,
};

const u8 *const sPeepingEyeAnimSets[] = {
    sPeepingEyeIdleSteps,
    sPeepingEyeHitSteps,
    sPeepingEyeLookDownSteps,
    sPeepingEyeLookUpSteps,
};
