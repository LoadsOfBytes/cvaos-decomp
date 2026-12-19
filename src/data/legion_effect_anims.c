/*
 * Legion palette animations and two of its animation scripts, generated from the ROM.
 */
#include "types.h"
#include "anim_script_data.h"
#include "data/enemy_data.h"
#include "data/graphics.h"

u8 sLegionPaletteAnim0[] = {
    PALETTE_ANIM(8),
        PALETTE_ANIM_FRAME(2, 10), PALETTE_ANIM_FRAME(3, 10), PALETTE_ANIM_FRAME(4, 10), PALETTE_ANIM_FRAME(5, 10),
        PALETTE_ANIM_FRAME(6, 10), PALETTE_ANIM_FRAME(7, 10), PALETTE_ANIM_FRAME(8, 200), PALETTE_ANIM_FRAME(8, 200),
};

u8 sLegionPaletteAnim1[] = {
    PALETTE_ANIM(12),
        PALETTE_ANIM_FRAME(8, 16), PALETTE_ANIM_FRAME(7, 8), PALETTE_ANIM_FRAME(6, 8), PALETTE_ANIM_FRAME(5, 8),
        PALETTE_ANIM_FRAME(4, 8), PALETTE_ANIM_FRAME(3, 8), PALETTE_ANIM_FRAME(2, 8), PALETTE_ANIM_FRAME(3, 8),
        PALETTE_ANIM_FRAME(4, 8), PALETTE_ANIM_FRAME(5, 8), PALETTE_ANIM_FRAME(6, 8), PALETTE_ANIM_FRAME(7, 8),
};

u8 sLegionAnimScript3[] = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(55, 100),
};

u8 sLegionDestructibleFragmentAnimScript[] = {
    ANIM_SCRIPT_INLINE(3),
        ANIM_STEP(55, 8), ANIM_STEP(9, 8), ANIM_STEP(10, 8),
};
