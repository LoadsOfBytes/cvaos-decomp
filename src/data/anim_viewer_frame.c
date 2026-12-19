/*
 * Animation viewer start frame and the assert strings of lt_inline.h, generated from the ROM.
 */
#include "types.h"
#include "hitbox.h"
#include "anim_script_data.h"
#include "dr_objhit_strings.h"
#include "data/engine_data.h"
#include "data/enemy_data.h"

const struct AnimViewerFrame sAnimViewerInitialFrame = {
    .scriptHeader = 0x10001,
    .pad_5 = {
        10, 0, 0,
    },
};

DR_OBJHIT_STRINGS(sAnimViewerUnusedText0);

/* A hit box, a one-step animation script and two more boxes; nothing refers to them. */
const u32 sAnimViewerUnusedBox[] = {
    HITBOX(-8, -24, 16, 24),
};

const u8 sAnimViewerUnusedAnimScript[] = {
    ANIM_SCRIPT_INLINE(1),
        ANIM_STEP(2, 7),
};

const u32 sAnimViewerUnusedBoxes[] = {
    HITBOX(-12, -12, 24, 24),
    HITBOX(-6, -6, 12, 12),
};

DR_OBJHIT_STRINGS(sAnimViewerUnusedText1);

DR_OBJHIT_STRINGS(sAnimViewerUnusedText2);

DR_OBJHIT_STRINGS(sAnimViewerUnusedText3);

/* Strings of the asserts in lt_inline.h (Werejaguar_DamagePlayerOnContact). */
const char sAssertFileLtInline[] __attribute__((aligned(4))) = "../../lt_inline.h";

const char sAssertExprOpdId[] __attribute__((aligned(4))) =
    "(opd_id_ >= 0) && (opd_id_ < DR_SPRITE_OPD_NUM)";

const char sAssertExprBlock[] __attribute__((aligned(4))) =
    "( block_ >= 0 ) && (block_ < DrVramObjGetBlockNum())";

DR_OBJHIT_STRINGS(sAnimViewerUnusedText4);
