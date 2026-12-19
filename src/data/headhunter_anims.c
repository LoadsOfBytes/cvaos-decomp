/*
 * Headhunter part animations, generated from the ROM (scripts 1 and 2 hold a
 * second one-step script that the code does not start).
 */
#include "types.h"
#include "anim_script_data.h"
#include "data/enemy_data.h"
#include "data/graphics.h"

const u8 sHeadhunterAnimScript0[] = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(1, 120),
};

const u8 sHeadhunterAnimScript1[] = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(14, 120),
    /* +0x8 */
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(24, 120),
};

const u8 sHeadhunterAnimScript2[] = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(51, 120),
    /* +0x8 */
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(79, 120),
};
