/*
 * Generated from the ROM: sRoomDecorationVariants
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/object_data.h"

void RoomDecorationVariant0_Update(struct EwramData_EntityData *entity);
void RoomDecorationVariant2_Update(struct EwramData_EntityData *entity);

extern u8 sRoomEffectParallaxSpriteGfx[];
extern u8 sRoomEffectParallaxSpritePalette[];
extern u8 sRoomEffectParallaxSpriteSpriteSheet[];
extern u8 sRollerGfx[];
extern u8 sTopFloorPropPalette[];
extern u8 sRollerSpriteSheet[];

const struct RoomDecorationVariantDefinition sRoomDecorationVariants[] = {
    {
        .graphics = sRoomEffectParallaxSpriteGfx + 0x8,
        .palette = sRoomEffectParallaxSpritePalette + 0x24,
        .spriteSheet = sRoomEffectParallaxSpriteSpriteSheet + 0x170,
        .spriteLayer = 28,
        .updateFunc = RoomDecorationVariant0_Update,
    },
    {
        .graphics = sRoomEffectParallaxSpriteGfx + 0x10,
        .palette = sRoomEffectParallaxSpritePalette + 0x48,
        .spriteSheet = sRoomEffectParallaxSpriteSpriteSheet + 0x1E4,
        .spriteLayer = 28,
        .flags = 8,
    },
    {
        .graphics = sRollerGfx + 0x8,
        .palette = sTopFloorPropPalette,
        .spriteSheet = sRollerSpriteSheet + 0xD0,
        .spriteLayer = 31,
        .flags = 4,
        .updateFunc = RoomDecorationVariant2_Update,
    },
    {
        .graphics = sRollerGfx + 0x8,
        .palette = sTopFloorPropPalette,
        .spriteSheet = sRollerSpriteSheet + 0xD0,
        .spriteLayer = 31,
        .flags = 6,
        .updateFunc = RoomDecorationVariant2_Update,
    },
};

