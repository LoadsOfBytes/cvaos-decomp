/*
 * Sprite frames of the timed particle and the animation scripts of
 * sParticleAnimEntries[4..8], generated from the ROM.
 */
#include "types.h"
#include "anim_script_data.h"
#include "data/engine_data.h"

const u8 sTimedParticleFrames[] = {
    52, 53, 54, 73,
};

const u8 sParticleAnimScript0[] = {
    ANIM_SCRIPT_INLINE(4),
        ANIM_STEP(73, 3), ANIM_STEP(54, 7), ANIM_STEP(53, 7), ANIM_STEP(52, 3),
};

const u8 sParticleAnimScript1[] = {
    ANIM_SCRIPT_INLINE(3),
        ANIM_STEP(73, 3), ANIM_STEP(54, 3), ANIM_STEP(53, 3),
};

const u8 sParticleAnimScript2[] = {
    ANIM_SCRIPT_INLINE(3),
        ANIM_STEP(73, 3), ANIM_STEP(54, 2), ANIM_STEP(53, 2),
};

const u8 sParticleAnimScript3[] = {
    ANIM_SCRIPT_INLINE(8),
        ANIM_STEP(73, 4), ANIM_STEP(54, 4), ANIM_STEP(73, 4), ANIM_STEP(54, 4),
        ANIM_STEP(73, 4), ANIM_STEP(54, 4), ANIM_STEP(53, 4), ANIM_STEP(52, 4),
};

const u8 sParticleAnimScript4[] = {
    ANIM_SCRIPT_INLINE(4),
        ANIM_STEP(73, 2), ANIM_STEP(54, 4), ANIM_STEP(53, 4), ANIM_STEP(52, 2),
};
