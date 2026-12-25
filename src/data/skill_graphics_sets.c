/*
 * Graphics (graphics, palette, sprite sheet) of the soul skill effects, indexed by
 * RedSoulInfo graphicsIndex, generated from the ROM.
 */
#include "types.h"
#include "hitbox.h"
#include "data/player_data.h"
#include "data/graphics.h"

extern u8 sBladeSoulVariant0Gfx[];
extern u8 sBladeSoulVariant0Palette[];
extern u8 sBladeSoulVariant0SpriteSheet[];
extern u8 sBladeSoulVariant2Gfx[];
extern u8 sBladeSoulVariant2Palette[];
extern u8 sBladeSoulVariant2SpriteSheet[];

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
        .graphics = sSkillGfx_081CD0CC,
        .palette = sSkillPalette_0820B08C,
        .spriteSheet = sSkillSpriteSheet_08230F88,
    },
    {
        .graphics = sSkillGfx_081CD8D0,
        .palette = sSkillPalette_0820B0B0,
        .spriteSheet = sSkillSpriteSheet_082311F8,
    },
    {
        .graphics = sSkillGfx_081CE0D4,
        .palette = sSkillPalette_0820B0D4,
        .spriteSheet = sSkillSpriteSheet_08231350,
    },
    {
        .graphics = sSkillGfx_081CE8D8,
        .palette = sSkillPalette_0820B0F8,
        .spriteSheet = sSkillSpriteSheet_082313A0,
    },
    {
        .graphics = sDebugLinkTestWalkerGfx,
        .palette = sDebugLinkTestWalkerPalette,
        .spriteSheet = sDebugLinkTestWalkerSpriteSheet,
    },
    {
        .graphics = sSkillGfx_081CF8E0,
        .palette = sSkillPalette_0820B140,
        .spriteSheet = sSkillSpriteSheet_08231740,
    },
    {
        .graphics = sSkillGfx_081D00E4,
        .palette = sSkillPalette_0820B164,
        .spriteSheet = sSkillSpriteSheet_0823199C,
    },
    {
        .graphics = sSkillGfx_081D08E8,
        .palette = sSkillLightningDollPalette,
        .spriteSheet = sSkillSpriteSheet_08231B64,
    },
    {
        .graphics = sSkillGfx_081D10EC,
        .palette = sSkillPalette_0820B1CC,
        .spriteSheet = sSkillSpriteSheet_08231F30,
    },
    {
        .graphics = sSkillGfx_081D18F0,
        .palette = sSkillPalette_0820B1F0,
        .spriteSheet = sSkillSpriteSheet_082321E4,
    },
    {
        .graphics = sSkillGfx_081D20F4,
        .palette = sSkillPalette_0820B214,
        .spriteSheet = sSkillSpriteSheet_08232300,
    },
    {
        .graphics = sSkillGfx_081D28F8,
        .palette = sSkillPalette_0820B238,
        .spriteSheet = sSkillSpriteSheet_08232690,
    },
    {
        .graphics = sSkillGfx_081D30FC,
        .palette = sSkillPalette_0820B25C,
        .spriteSheet = sSkillSpriteSheet_08232C18,
    },
    {
        .graphics = sSkillGfx_081D3900,
        .palette = sSkillPalette_0820B280,
        .spriteSheet = sSkillSpriteSheet_082331BC,
    },
    {
        .graphics = sSkillGfx_081D4104,
        .palette = sSkillPalette_0820B2A4,
        .spriteSheet = sSkillSpriteSheet_082332D0,
    },
    {
        .graphics = sSkillGfx_081D4908,
        .palette = sSkillPalette_0820B2C8,
        .spriteSheet = sSkillSpriteSheet_082338A4,
    },
    {
        .graphics = sSkillGfx_081D510C,
        .palette = sSkillPalette_0820B2EC,
        .spriteSheet = sSkillSpriteSheet_08233BCC,
    },
    {
        .graphics = sSkillGfx_081D5910,
        .palette = sSkillPalette_0820B310,
        .spriteSheet = sSkillSpriteSheet_08233FA8,
    },
    {
        .graphics = sSkillGfx_081D6114,
        .palette = sSkillPalette_0820B334,
        .spriteSheet = sSkillSpriteSheet_0823415C,
    },
    {
        .graphics = sSkillGfx_081D6918,
        .palette = sSkillPalette_0820B358,
        .spriteSheet = sSkillSpriteSheet_0823445C,
    },
    {
        .graphics = sSkillGfx_081D711C,
        .palette = sSkillPalette_0820B37C,
        .spriteSheet = sSkillSpriteSheet_0823469C,
    },
    {
        .graphics = sSkillGfx_081D7920,
        .palette = sSkillPalette_0820B3A0,
        .spriteSheet = sSkillSpriteSheet_082346F8,
    },
    {
        .graphics = sSkillGfx_081D8124,
        .palette = sSkillPalette_0820B3C4,
        .spriteSheet = sSkillSpriteSheet_082347BC,
    },
    {
        .graphics = sSkillGfx_081D8928,
        .palette = sSkillPalette_0820B3E8,
        .spriteSheet = sSkillSpriteSheet_08234BB4,
    },
    {
        .graphics = sSkillGfx_081D912C,
        .palette = sSkillPalette_0820B40C,
        .spriteSheet = sSkillSpriteSheet_08234CDC,
    },
    {
        .graphics = sSkillGfx_081D9930,
        .palette = sSkillPalette_0820B430,
        .spriteSheet = sSkillSpriteSheet_08234F90,
    },
    {
        .graphics = sSkillGfx_081DA134,
        .palette = sSkillPalette_0820B454,
        .spriteSheet = sSkillSpriteSheet_0823512C,
    },
    {
        .graphics = sSkillGfx_081DA938,
        .palette = sSkillPalette_0820B478,
        .spriteSheet = sSkillSpriteSheet_08235684,
    },
    {
        .graphics = sSkillGfx_081DB13C,
        .palette = sSkillPalette_0820B49C,
        .spriteSheet = sSkillSpriteSheet_08235C8C,
    },
    {
        .graphics = sSkillGfx_081DB940,
        .palette = sSkillPalette_0820B4C0,
        .spriteSheet = sSkillSpriteSheet_08235F04,
    },
    {
        .graphics = sSkillGfx_0825EB14,
        .palette = sSkillPalette_08266470,
        .spriteSheet = sSkillSpriteSheet_0826702C,
    },
    {
        .graphics = sSkillGfx_0825F318,
        .palette = sSkillPalette_08266494,
        .spriteSheet = sSkillSpriteSheet_08267154,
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
