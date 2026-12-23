/*
 * Generated from the ROM (2 tables).
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/object_data.h"
#include "constants/room_entities.h"

extern u8 sGardenAnimatedPropGfx[];
extern u8 sAreaPropsPalette2[];
extern u8 sGardenAnimatedPropSpriteSheet[];
extern u8 sChaoticRealmPortalGfx[];
extern u8 sChaoticRealmPortalSpriteSheet[];
extern u8 sGardenPropGfx[];
extern u8 sGardenPropSpriteSheet[];
extern u8 sSparkEmitterGfx[];
extern u8 sClockTowerPlatformPalette[];
extern u8 sSparkEmitterSpriteSheet[];

const struct ObjectVariant sVerticalPlatformVariants[] = {
    [PLATFORM_GARDEN] = {
        .graphics = sGardenAnimatedPropGfx,
        .palette = sAreaPropsPalette2,
        .sprites = sGardenAnimatedPropSpriteSheet,
        .paletteIndex = 6,
        .delay = 2,
    },
    [PLATFORM_GARDEN_2] = {
        .graphics = sChaoticRealmPortalGfx,
        .palette = sAreaPropsPalette2,
        .sprites = sChaoticRealmPortalSpriteSheet,
        .animation = 2,
        .paletteIndex = 6,
        .delay = 2,
    },
    [PLATFORM_RESERVOIR] = {
        .graphics = sGardenPropGfx + 0x8,
        .palette = sAreaPropsPalette2 + 0x144,
        .sprites = sGardenPropSpriteSheet + 0x94,
        .delay = 2,
    },
    [PLATFORM_CLOCK_TOWER] = {
        .graphics = sSparkEmitterGfx + 0x8,
        .palette = sClockTowerPlatformPalette,
        .sprites = sSparkEmitterSpriteSheet + 0x94,
        .delay = 2,
    },
};

const struct ObjectVariant sHorizontalPlatformVariants[] = {
    [PLATFORM_GARDEN] = {
        .graphics = sGardenAnimatedPropGfx,
        .palette = sAreaPropsPalette2,
        .sprites = sGardenAnimatedPropSpriteSheet,
        .paletteIndex = 6,
        .delay = 2,
    },
    [PLATFORM_GARDEN_2] = {
        .graphics = sChaoticRealmPortalGfx,
        .palette = sAreaPropsPalette2,
        .sprites = sChaoticRealmPortalSpriteSheet,
        .animation = 2,
        .paletteIndex = 6,
        .delay = 2,
    },
    [PLATFORM_RESERVOIR] = {
        .graphics = sGardenPropGfx + 0x8,
        .palette = sAreaPropsPalette2 + 0x144,
        .sprites = sGardenPropSpriteSheet + 0x94,
        .delay = 2,
    },
    [PLATFORM_CLOCK_TOWER] = {
        .graphics = sSparkEmitterGfx + 0x8,
        .palette = sClockTowerPlatformPalette,
        .sprites = sSparkEmitterSpriteSheet + 0x94,
        .delay = 2,
    },
};
