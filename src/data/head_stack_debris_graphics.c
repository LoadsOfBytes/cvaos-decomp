/*
 * Generated from the ROM: sHeadStackDebrisGraphics
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/enemy_data.h"

extern u8 sCockatriceFamilyGfx[];
extern u8 sCockatriceFamilyPalette[];
extern u8 sCockatriceFamilySpriteSheet[];

const struct HeadStackGraphics sHeadStackDebrisGraphics[] = {
    {
        .graphics = sCockatriceFamilyGfx + 0x8,
        .palette = sCockatriceFamilyPalette + 0x44,
        .spriteSheet = sCockatriceFamilySpriteSheet + 0x5F8,
        .firstDebrisFrame = 21,
        .lastDebrisFrame = 23,
    },
    {
        .graphics = sCockatriceFamilyGfx + 0x8,
        .palette = sCockatriceFamilyPalette + 0x44,
        .spriteSheet = sCockatriceFamilySpriteSheet + 0xE9C,
        .firstDebrisFrame = 28,
        .lastDebrisFrame = 31,
    },
};

