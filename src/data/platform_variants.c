/*
 * Generated from the ROM (2 tables).
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/object_data.h"
#include "constants/room_entities.h"
#include "data/graphics.h"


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
        .graphics = sPlatformGfx_081CBEF4,
        .palette = sPlatformPalette_0820A308,
        .sprites = sPlatformSpriteSheet_082118D8,
        .delay = 2,
    },
    [PLATFORM_CLOCK_TOWER] = {
        .graphics = sPlatformGfx_081CBF04,
        .palette = sClockTowerPlatformPalette,
        .sprites = sPlatformSpriteSheet_08211D44,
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
        .graphics = sPlatformGfx_081CBEF4,
        .palette = sPlatformPalette_0820A308,
        .sprites = sPlatformSpriteSheet_082118D8,
        .delay = 2,
    },
    [PLATFORM_CLOCK_TOWER] = {
        .graphics = sPlatformGfx_081CBF04,
        .palette = sClockTowerPlatformPalette,
        .sprites = sPlatformSpriteSheet_08211D44,
        .delay = 2,
    },
};
