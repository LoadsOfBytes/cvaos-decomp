/*
 * Graphics of the object table entries (shop_update.c), generated from the ROM.
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/object_data.h"
#include "data/graphics.h"

extern u8 sJuliusEntityGfx[];

const struct ObjectTableGraphics sObjectTableGraphics[12] = {
    {
        .palette = sObjectPalette_0820C598,
        .spriteSheet = sObjectSpriteSheet_082589FC,
        .graphics = sObjectGfx_08208304,
    },
    {
        .palette = sObjectPalette_0820C52C,
        .spriteSheet = sObjectSpriteSheet_08258050,
        .graphics = sObjectGfx_082052F8,
    },
    {
        .palette = sObjectPalette_0820C550,
        .spriteSheet = sObjectSpriteSheet_0825847C,
        .graphics = sObjectGfx_082062FC,
    },
    {
        .palette = sObjectPalette_0820C574,
        .spriteSheet = sObjectSpriteSheet_082587BC,
        .graphics = sObjectGfx_08207300,
    },
    {
        .palette = sGrahamPalette1,
        .spriteSheet = sGrahamSpriteSheet1,
        .graphics = sGrahamGfx1,
    },
    {
        .palette = sObjectPalette_0825C344,
        .spriteSheet = sObjectSpriteSheet_0825E01C,
        .graphics = sObjectGfx_0825921C,
    },
    {
        .palette = sJuliusEntityPalette,
        .spriteSheet = sJuliusSpriteSheet,
        .graphics = (u8 *)sJuliusGfxFrame0,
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
        .palette = sEventSceneEndingPalette2,
        .spriteSheet = sObjectSpriteSheet_08267FFC,
        .graphics = sObjectGfx_08262394,
    },
};
