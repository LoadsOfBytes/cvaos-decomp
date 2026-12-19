/*
 * Chaotic Realm vortex (object 0x2D): palette animation and the animation scripts of
 * its effect sprites, generated from the ROM.
 */
#include "types.h"
#include "anim_script_data.h"
#include "data/graphics.h"
#include "data/object_data.h"

u8 sChaoticRealmVortexPaletteAnim[] = {
    PALETTE_ANIM(12),
        PALETTE_ANIM_FRAME(0, 59), PALETTE_ANIM_FRAME(1, 3), PALETTE_ANIM_FRAME(2, 3), PALETTE_ANIM_FRAME(3, 3),
        PALETTE_ANIM_FRAME(2, 3), PALETTE_ANIM_FRAME(1, 3), PALETTE_ANIM_FRAME(0, 159), PALETTE_ANIM_FRAME(1, 3),
        PALETTE_ANIM_FRAME(2, 3), PALETTE_ANIM_FRAME(3, 3), PALETTE_ANIM_FRAME(2, 3), PALETTE_ANIM_FRAME(1, 3),
};

u8 sChaoticRealmVortexEffectAnimScriptVariant0[] = {
    ANIM_SCRIPT_INLINE(4),
        ANIM_STEP(1, 11), ANIM_STEP(2, 11), ANIM_STEP(5, 15), ANIM_STEP(4, 15),
};

u8 sChaoticRealmVortexEffectAnimScript[] = {
    ANIM_SCRIPT_INLINE(3),
        ANIM_STEP(6, 11), ANIM_STEP(7, 11), ANIM_STEP(8, 11),
};
