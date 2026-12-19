/*
 * Graphics of the object table entries (shop_update.c), generated from the ROM.
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/object_data.h"

extern u8 sSavePromptBgPalette[];
extern u8 sWarpRoomSpriteSheet[];
extern u8 sWarpRoomGfx[];
extern u8 sGrahamPalette1[];
extern u8 sGrahamSpriteSheet1[];
extern u8 sGrahamGfx1[];
extern u8 sKickerSkeletonPalette[];
extern u8 sKickerSkeletonSpriteSheet[];
extern u8 sKickerSkeletonGfx[];
extern u8 sJuliusEntityPalette[];
extern u8 sJuliusSpriteSheet[];
extern u8 sJuliusGfxFrame0[];
extern u8 sJuliusEntityGfx[];
extern u8 sWingedSkeletonPalette[];
extern u8 sWingedSkeletonSpriteSheet[];
extern u8 sWingedSkeletonGfx[];
extern u8 sSkeletonWaiterSkeletonPalette[];
extern u8 sSkeletonSpriteSheet[];
extern u8 sSkeletonGfx[];
extern u8 sDeadCrusaderSkeletonKnightPalette[];
extern u8 sDeadCrusaderSkeletonKnightSpriteSheet[];
extern u8 sDeadCrusaderSkeletonKnightGfx[];
extern u8 sEventSceneEndingPalette[];
extern u8 sEventSceneEndingSpriteSheet[];
extern u8 sEventSceneEndingGfx[];

const struct ObjectTableGraphics sObjectTableGraphics[12] = {
    {
        .palette = sSavePromptBgPalette + 0x170,
        .spriteSheet = sWarpRoomSpriteSheet + 0xE24,
        .graphics = sWarpRoomGfx + 0x3014,
    },
    {
        .palette = sSavePromptBgPalette + 0x104,
        .spriteSheet = sWarpRoomSpriteSheet + 0x478,
        .graphics = sWarpRoomGfx + 0x8,
    },
    {
        .palette = sSavePromptBgPalette + 0x128,
        .spriteSheet = sWarpRoomSpriteSheet + 0x8A4,
        .graphics = sWarpRoomGfx + 0x100C,
    },
    {
        .palette = sSavePromptBgPalette + 0x14C,
        .spriteSheet = sWarpRoomSpriteSheet + 0xBE4,
        .graphics = sWarpRoomGfx + 0x2010,
    },
    {
        .palette = sGrahamPalette1,
        .spriteSheet = sGrahamSpriteSheet1,
        .graphics = sGrahamGfx1,
    },
    {
        .palette = sKickerSkeletonPalette + 0x24,
        .spriteSheet = sKickerSkeletonSpriteSheet + 0x5C4,
        .graphics = sKickerSkeletonGfx + 0x8,
    },
    {
        .palette = sJuliusEntityPalette,
        .spriteSheet = sJuliusSpriteSheet,
        .graphics = sJuliusGfxFrame0,
    },
    {
        .palette = sJuliusEntityPalette,
        .spriteSheet = sJuliusSpriteSheet,
        .graphics = sJuliusEntityGfx,
    },
    {
        .palette = sWingedSkeletonPalette,
        .spriteSheet = sWingedSkeletonSpriteSheet,
        .graphics = sWingedSkeletonGfx,
    },
    {
        .palette = sSkeletonWaiterSkeletonPalette,
        .spriteSheet = sSkeletonSpriteSheet,
        .graphics = sSkeletonGfx,
    },
    {
        .palette = sDeadCrusaderSkeletonKnightPalette,
        .spriteSheet = sDeadCrusaderSkeletonKnightSpriteSheet,
        .graphics = sDeadCrusaderSkeletonKnightGfx,
    },
    {
        .palette = sEventSceneEndingPalette + 0x84,
        .spriteSheet = sEventSceneEndingSpriteSheet + 0x118,
        .graphics = sEventSceneEndingGfx + 0x2004,
    },
};
