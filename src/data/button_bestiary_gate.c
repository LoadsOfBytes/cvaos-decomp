/*
 * Button config slots, bestiary attribute icons and the gate palette animations,
 * generated from the ROM.
 */
#include "types.h"
#include "anim_script_data.h"
#include "data/menu_data.h"
#include "data/graphics.h"

const u8 sButtonConfigChoiceSlots[4] = {
    0, 1, 3, 2,
};

/* Two background maps after the slots; nothing refers to this table. */
void *const sButtonConfigUnusedBgMaps[] = {
    sBestiaryMenuBgMap,
    &sBestiaryDetailBgMap,
};

const struct BestiaryAttributeIcon sBestiaryAttributeIcons[9] = {
    { .tileColumn = 0xF, .tileRow = 6 },
    { .tileColumn = 0xF, .tileRow = 9 },
    { .tileColumn = 0xF, .tileRow = 0xA },
    { .tileColumn = 0xF, .tileRow = 0xB },
    { .tileColumn = 0xF, .tileRow = 0xC },
    { .tileColumn = 0xF, .tileRow = 0xD },
    { .tileColumn = 0xF, .tileRow = 0xF },
    { .tileColumn = 0xE, .tileRow = 0xF },
    { .tileColumn = 0xF, .tileRow = 0xE },
};

u8 sGatePaletteAnim0[] = {
    PALETTE_ANIM(3),
        PALETTE_ANIM_FRAME(3, 7), PALETTE_ANIM_FRAME(4, 7), PALETTE_ANIM_FRAME(5, 7),
};

/* Two palette animations back to back; the second is not started. */
u8 sGatePaletteAnim1[] = {
    PALETTE_ANIM(4),
        PALETTE_ANIM_FRAME(9, 10), PALETTE_ANIM_FRAME(10, 10), PALETTE_ANIM_FRAME(11, 10), PALETTE_ANIM_FRAME(10, 10),
    PALETTE_ANIM(4),
        PALETTE_ANIM_FRAME(6, 20), PALETTE_ANIM_FRAME(7, 20), PALETTE_ANIM_FRAME(8, 20), PALETTE_ANIM_FRAME(7, 20),
};
