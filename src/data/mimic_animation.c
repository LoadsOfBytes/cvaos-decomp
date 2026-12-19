/*
 * Mimic animation (a one-step inline animation script), from the ROM.
 */
#include "types.h"
#include "anim_script_data.h"
#include "data/enemy_data.h"

const union MimicAnimation sMimicAnimation = { .bytes = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(0, 120),
} };
