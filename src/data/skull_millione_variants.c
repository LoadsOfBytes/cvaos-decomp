/*
 * Generated from the ROM: sSkullMillioneFamilyVariants
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "structs/enemy_variant_b7e80.h"

extern u8 sDeathSpriteSheet[];

const struct SkullMillioneFamilyVariant sSkullMillioneFamilyVariants[] = {
    {
        .sprites = sDeathSpriteSheet + 0xC98,
        .palette = 2,
        .swayMultiplier = 4,
        .activationDelay = 32,
        .effectType = 0x40,
        .approachSpeed = 0x100000,
        .diveSpeed = 0x50000,
    },
    {
        .sprites = sDeathSpriteSheet + 0x6EC,
        .behaviorFlags = 3,
        .swayMultiplier = 2,
        .activationDelay = 32,
        .effectType = 0x80,
        .approachSpeed = 0x140000,
        .diveSpeed = 0x40000,
    },
    {
        .sprites = sDeathSpriteSheet + 0x6EC,
        .palette = 1,
        .behaviorFlags = 1,
        .swayMultiplier = 8,
        .effectFlags = 1,
        .approachSpeed = 0x180000,
        .diveSpeed = 0x40000,
    },
};

