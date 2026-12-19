/*
 * Graphics (graphics, palette, sprite sheet) of the soul skill effects, indexed by
 * RedSoulInfo graphicsIndex, generated from the ROM.
 */
#include "types.h"
#include "hitbox.h"
#include "data/player_data.h"

extern u8 sBigGolemGfx2[];
extern u8 sBigGolemPalette[];
extern u8 sBigGolemSpriteSheet2[];
extern u8 sBladeSoulVariant0Gfx[];
extern u8 sBladeSoulVariant0Palette[];
extern u8 sBladeSoulVariant0SpriteSheet[];
extern u8 sBladeSoulVariant2Gfx[];
extern u8 sBladeSoulVariant2Palette[];
extern u8 sBladeSoulVariant2SpriteSheet[];
extern u8 sDebugLinkTestWalkerGfx[];
extern u8 sDebugLinkTestWalkerPalette[];
extern u8 sDebugLinkTestWalkerSpriteSheet[];
extern u8 sSkillLightningDollPalette[];

struct SoulGraphicsResources sSkillGraphicsSets[34] = {
    {
        .graphics = sBladeSoulVariant2Gfx,
        .palette = sBladeSoulVariant2Palette,
        .spriteSheet = sBladeSoulVariant2SpriteSheet,
    },
    {
        .graphics = sBladeSoulVariant0Gfx,
        .palette = sBladeSoulVariant0Palette,
        .spriteSheet = sBladeSoulVariant0SpriteSheet,
    },
    {
        .graphics = sBladeSoulVariant0Gfx + 0x804,
        .palette = sBladeSoulVariant0Palette + 0x24,
        .spriteSheet = sBladeSoulVariant0SpriteSheet + 0x4A8,
    },
    {
        .graphics = sBladeSoulVariant0Gfx + 0x1008,
        .palette = sBladeSoulVariant0Palette + 0x48,
        .spriteSheet = sBladeSoulVariant0SpriteSheet + 0x718,
    },
    {
        .graphics = sBladeSoulVariant0Gfx + 0x180C,
        .palette = sBladeSoulVariant0Palette + 0x6C,
        .spriteSheet = sBladeSoulVariant0SpriteSheet + 0x870,
    },
    {
        .graphics = sBladeSoulVariant0Gfx + 0x2010,
        .palette = sBladeSoulVariant0Palette + 0x90,
        .spriteSheet = sBladeSoulVariant0SpriteSheet + 0x8C0,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx,
        .palette = sDebugLinkTestWalkerPalette,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x804,
        .palette = sDebugLinkTestWalkerPalette + 0x24,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x1C8,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x1008,
        .palette = sDebugLinkTestWalkerPalette + 0x48,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x424,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x180C,
        .palette = sSkillLightningDollPalette,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x5EC,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x2010,
        .palette = sSkillLightningDollPalette + 0x44,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x9B8,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x2814,
        .palette = sSkillLightningDollPalette + 0x68,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0xC6C,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x3018,
        .palette = sSkillLightningDollPalette + 0x8C,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0xD88,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x381C,
        .palette = sSkillLightningDollPalette + 0xB0,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x1118,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x4020,
        .palette = sSkillLightningDollPalette + 0xD4,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x16A0,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x4824,
        .palette = sSkillLightningDollPalette + 0xF8,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x1C44,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x5028,
        .palette = sSkillLightningDollPalette + 0x11C,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x1D58,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x582C,
        .palette = sSkillLightningDollPalette + 0x140,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x232C,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x6030,
        .palette = sSkillLightningDollPalette + 0x164,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x2654,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x6834,
        .palette = sSkillLightningDollPalette + 0x188,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x2A30,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x7038,
        .palette = sSkillLightningDollPalette + 0x1AC,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x2BE4,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x783C,
        .palette = sSkillLightningDollPalette + 0x1D0,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x2EE4,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x8040,
        .palette = sSkillLightningDollPalette + 0x1F4,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x3124,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x8844,
        .palette = sSkillLightningDollPalette + 0x218,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x3180,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x9048,
        .palette = sSkillLightningDollPalette + 0x23C,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x3244,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0x984C,
        .palette = sSkillLightningDollPalette + 0x260,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x363C,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0xA050,
        .palette = sSkillLightningDollPalette + 0x284,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x3764,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0xA854,
        .palette = sSkillLightningDollPalette + 0x2A8,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x3A18,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0xB058,
        .palette = sSkillLightningDollPalette + 0x2CC,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x3BB4,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0xB85C,
        .palette = sSkillLightningDollPalette + 0x2F0,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x410C,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0xC060,
        .palette = sSkillLightningDollPalette + 0x314,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x4714,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx + 0xC864,
        .palette = sSkillLightningDollPalette + 0x338,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet + 0x498C,
    },
    {
        .graphics = sBigGolemGfx2 + 0x8,
        .palette = sBigGolemPalette + 0x44,
        .spriteSheet = sBigGolemSpriteSheet2 + 0x1B4,
    },
    {
        .graphics = sBigGolemGfx2 + 0x80C,
        .palette = sBigGolemPalette + 0x68,
        .spriteSheet = sBigGolemSpriteSheet2 + 0x2DC,
    },
};

/* Seventeen hit boxes after the table; nothing refers to them. */
u32 sSkillGraphicsSetsUnusedBoxes[] = {
    HITBOX(-10, -10, 20, 20),
    HITBOX(-1, -1, 2, 2),
    HITBOX(-10, -8, 20, 16),
    HITBOX(-8, -8, 16, 16),
    HITBOX(-28, -30, 56, 40),
    HITBOX(-8, -8, 16, 16),
    HITBOX(-4, -4, 8, 8),
    HITBOX(-16, -16, 32, 32),
    HITBOX(0, -16, 120, 32),
    HITBOX(-16, -8, 32, 16),
    HITBOX(-24, -16, 48, 32),
    HITBOX(-24, -24, 48, 48),
    HITBOX(-1, -1, 2, 2),
    HITBOX(8, -1, 2, 2),
    HITBOX(-8, -8, 16, 16),
    HITBOX(-64, -64, 127, 127),
    HITBOX(-6, -6, 12, 12),
};
