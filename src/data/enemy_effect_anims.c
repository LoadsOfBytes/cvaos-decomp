/*
 * Small enemy animation scripts and the Chaos 2 palette sequences, generated from the ROM.
 * A palette sequence is a step count, then {colour variant, frames} pairs
 * (Chaos2_StepPaletteSequence).
 */
#include "types.h"
#include "anim_script_data.h"
#include "data/enemy_data.h"
#include "data/graphics.h"

u8 sKyomaDemonHitAnimScript[] = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(11, 120),
};

u8 sChaos2PaletteSequence0[] = {
    6,
        2, 20, 13, 10, 14, 10, 15, 10, 13, 10, 2, 200,
};

u8 sChaos2PaletteSequence1[] = {
    6,
        2, 80, 13, 10, 14, 10, 15, 10, 13, 10, 2, 200,
};

u8 sChaos2PaletteSequence2[] = {
    6,
        2, 8, 13, 8, 14, 8, 15, 8, 13, 8, 2, 200,
};

u8 sChaos2PaletteSequence3[] = {
    13,
        13, 6, 14, 6, 15, 6, 13, 6, 13, 6, 14, 6,
        15, 6, 13, 6, 13, 6, 14, 6, 15, 6, 13, 6,
        2, 10,
    0, 0, /* padding before the next script */
};
u8 sChaos2SparkAnimScript[] = {
    ANIM_SCRIPT_INLINE(4),
        ANIM_STEP(73, 8), ANIM_STEP(54, 8), ANIM_STEP(53, 8), ANIM_STEP(52, 99),
};

u8 sChaos2SnakeHeadFireAnimScript[] = {
    ANIM_SCRIPT_INLINE(11),
        ANIM_STEP(7, 20), ANIM_STEP(8, 10), ANIM_STEP(9, 9), ANIM_STEP(8, 8),
        ANIM_STEP(9, 7), ANIM_STEP(8, 6), ANIM_STEP(9, 5), ANIM_STEP(8, 4),
        ANIM_STEP(9, 3), ANIM_STEP(7, 30), ANIM_STEP(5, 2),
};

u8 sTsuchinokoHitAnimScript[] = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(15, 120),
};

u8 sSkyFishFlyAnimScript[] = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(0, 120),
};

u8 sSkyFishHitAnimScript[] = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(13, 120),
};
