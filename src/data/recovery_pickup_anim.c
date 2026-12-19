/*
 * Animation of the boss recovery pickup particle, generated from the ROM.
 */
#include "types.h"
#include "anim_script_data.h"
#include "data/enemy_data.h"

const u8 sRecoveryPickupParticleAnimScript[] = {
    ANIM_SCRIPT_INLINE(4),
        ANIM_STEP(52, 8), ANIM_STEP(53, 8), ANIM_STEP(54, 8), ANIM_STEP(73, 8),
};
