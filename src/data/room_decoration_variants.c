/*
 * Generated from the ROM: sRoomDecorationVariants
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/object_data.h"
#include "data/graphics.h"

void RoomDecorationVariant0_Update(struct Entity *entity);
void RoomDecorationVariant2_Update(struct Entity *entity);


const struct RoomDecorationVariantDefinition sRoomDecorationVariants[] = {
    {
        .graphics = sRoomDecoGfx_081CBE64,
        .palette = sRoomDecoPalette_08209F0C,
        .spriteSheet = sRoomDecoSpriteSheet_0820FFB4,
        .spriteLayer = 28,
        .updateFunc = RoomDecorationVariant0_Update,
    },
    {
        .graphics = sRoomDecoGfx_081CBE6C,
        .palette = sRoomDecoPalette_08209F30,
        .spriteSheet = sRoomDecoSpriteSheet_08210028,
        .spriteLayer = 28,
        .flags = 8,
    },
    {
        .graphics = sRoomDecoGfx_081CBEAC,
        .palette = sTopFloorPropPalette,
        .spriteSheet = sRoomDecoSpriteSheet_08210C30,
        .spriteLayer = 31,
        .flags = 4,
        .updateFunc = RoomDecorationVariant2_Update,
    },
    {
        .graphics = sRoomDecoGfx_081CBEAC,
        .palette = sTopFloorPropPalette,
        .spriteSheet = sRoomDecoSpriteSheet_08210C30,
        .spriteLayer = 31,
        .flags = 6,
        .updateFunc = RoomDecorationVariant2_Update,
    },
};
