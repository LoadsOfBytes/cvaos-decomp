/*
 * Generated from the ROM: sBreakablePropGraphics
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
extern u8 sTitleMenuGfx[];
extern u8 sPauseMenuBgGfxFlag3A[];
extern u8 sTitleMenuSpriteSheet[];
extern u8 sEventSceneEndingSpriteSheet[];

const struct BreakablePropGraphics sBreakablePropGraphics[] = {
    {
        .graphics = sPushBlockGroupGfx + 0x20,
        .palette = sPushBlockGroupPalette + 0x1D0,
        .sprites = sPushBlockGroupSpriteSheet + 0x4C0,
    },
    {
        .graphics = sPushBlockGroupGfx + 0x28,
        .palette = sPushBlockGroupPalette + 0x1F4,
        .sprites = sPushBlockGroupSpriteSheet + 0x638,
    },
    {
        .graphics = sPushBlockGroupGfx + 0x30,
        .palette = sPushBlockGroupPalette + 0x218,
        .sprites = sPushBlockGroupSpriteSheet + 0x7B8,
    },
    {
        .graphics = sPushBlockGroupGfx + 0x38,
        .palette = sPushBlockGroupPalette + 0x23C,
        .sprites = sPushBlockGroupSpriteSheet + 0x938,
    },
    {
        .graphics = sPushBlockGroupGfx + 0x40,
        .palette = sPushBlockGroupPalette + 0x260,
        .sprites = sPushBlockGroupSpriteSheet + 0xAB0,
    },
    {
        .graphics = sSwingDoorSpriteSheet + 0x20,
        .palette = sGameOverGfx3 + 0x1028,
        .sprites = sGameOverPalette + 0x20C,
    },
    {
        .graphics = sSwingDoorSpriteSheet + 0x28,
        .palette = sGameOverGfx3 + 0x104C,
        .sprites = sGameOverPalette + 0x38C,
    },
    {
        .graphics = sSwingDoorSpriteSheet + 0x30,
        .palette = sGameOverGfx3 + 0x1070,
        .sprites = sGameOverPalette + 0x568,
    },
    {
        .graphics = sSwingDoorSpriteSheet + 0x38,
        .palette = sGameOverGfx3 + 0x1094,
        .sprites = sGameOverPalette + 0x638,
    },
    {
        .graphics = sSwingDoorSpriteSheet + 0x40,
        .palette = sGameOverGfx3 + 0x10B8,
        .sprites = sGameOverPalette + 0x708,
    },
    {
        .graphics = sSwingDoorSpriteSheet + 0x48,
        .palette = sGameOverGfx3 + 0x10DC,
        .sprites = sGameOverPalette + 0x7D8,
    },
    {
        .graphics = sTitleMenuGfx + 0x10,
        .palette = sPauseMenuBgGfxFlag3A + 0x2004,
        .sprites = sTitleMenuSpriteSheet + 0x134,
    },
    {
        .graphics = sTitleMenuGfx + 0x18,
        .palette = sPauseMenuBgGfxFlag3A + 0x2028,
        .sprites = sTitleMenuSpriteSheet + 0x1FC,
    },
    {
        .graphics = sEventSceneEndingSpriteSheet + 0x128,
        .palette = sEventSceneEndingSpriteSheet + 0x130,
        .sprites = sEventSceneEndingSpriteSheet + 0x348,
    },
};

