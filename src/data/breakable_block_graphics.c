/*
 * Generated from the ROM: sBreakableBlockGraphics
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/object_data.h"

extern u8 sPushBlockGroupGfx[];
extern u8 sPushBlockGroupPalette[];
extern u8 sPushBlockGroupSpriteSheet[];
extern u8 sSwingDoorSpriteSheet[];
extern u8 sGameOverGfx3[];
extern u8 sGameOverPalette[];
extern u8 sReactivePropGfx[];
extern u8 sTopFloorPropPalette[];
extern u8 sReactivePropSpriteSheet[];
extern u8 sGameOverSpriteSheet[];
extern u8 sTitleMenuSpriteSheet[];
extern u8 sTitleMenuGfx[];

const struct BreakableBlockGraphics sBreakableBlockGraphics[] = {
    {
        .graphics = sPushBlockGroupGfx + 0x8,
        .palette = sPushBlockGroupPalette + 0x24,
        .spriteSheet = sPushBlockGroupSpriteSheet + 0x188,
    },
    {
        .graphics = sPushBlockGroupGfx + 0x10,
        .palette = sPushBlockGroupPalette + 0x108,
        .spriteSheet = sPushBlockGroupSpriteSheet + 0x25C,
    },
    {
        .graphics = sPushBlockGroupGfx + 0x18,
        .palette = sPushBlockGroupPalette + 0x18C,
        .spriteSheet = sPushBlockGroupSpriteSheet + 0x348,
    },
    {
        .graphics = sSwingDoorSpriteSheet + 0x18,
        .palette = sGameOverGfx3 + 0x1004,
        .spriteSheet = sGameOverPalette + 0x8C,
    },
    {
        .graphics = sSwingDoorSpriteSheet + 0x10,
        .palette = sPushBlockGroupPalette + 0x24,
        .spriteSheet = sPushBlockGroupSpriteSheet + 0x188,
    },
    {
        .graphics = sReactivePropGfx + 0x8,
        .palette = sTopFloorPropPalette,
        .spriteSheet = sReactivePropSpriteSheet + 0xF4,
    },
    {
        .graphics = sGameOverSpriteSheet + 0x10,
        .palette = sPushBlockGroupPalette + 0x108,
        .spriteSheet = sTitleMenuSpriteSheet + 0x6C,
    },
    {
        .graphics = sTitleMenuGfx + 0x8,
        .palette = sPushBlockGroupPalette + 0x24,
        .spriteSheet = sPushBlockGroupSpriteSheet + 0x188,
    },
};

