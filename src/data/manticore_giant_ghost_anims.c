/*
 * Manticore walk animation and Giant Ghost palette animation, generated from the ROM.
 */
#include "types.h"
#include "anim_script_data.h"
#include "data/enemy_data.h"
#include "data/graphics.h"

const u8 sManticoreWalkAnimScript[] = {
    ANIM_SCRIPT_INLINE(12),
        ANIM_STEP(8, 5), ANIM_STEP(9, 2), ANIM_STEP(10, 7), ANIM_STEP(11, 9),
        ANIM_STEP(10, 7), ANIM_STEP(9, 2), ANIM_STEP(8, 5), ANIM_STEP(9, 2),
        ANIM_STEP(12, 7), ANIM_STEP(13, 9), ANIM_STEP(12, 7), ANIM_STEP(9, 2),
};

u8 sGiantGhostPaletteAnim[] = {
    PALETTE_ANIM(3),
        PALETTE_ANIM_FRAME(0, 7), PALETTE_ANIM_FRAME(1, 7), PALETTE_ANIM_FRAME(2, 7),
};
