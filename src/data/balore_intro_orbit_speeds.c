/*
 * Orbit speeds of the pieces of the Balore intro, generated from the ROM.
 */
#include "types.h"
#include "hitbox.h"
#include "data/enemy_data.h"

const struct OrbitSpeed sBaloreIntroPieceOrbitSpeeds[16] = {
    { .y = 8 },
    { 0 },
    { .x = -0x20, .y = -0x18 },
    { .x = 0x20, .y = -0x18 },
    { .x = -0x1C, .y = -0x10 },
    { .x = 0x1C, .y = -0x10 },
    { .x = -0x18, .y = -8 },
    { .x = 0x18, .y = -8 },
    { .x = -0x14, .y = -8 },
    { .x = 0x14, .y = -8 },
    { .x = -0x10 },
    { .x = 0x10 },
    { .x = -0xC },
    { .x = 0xC },
    { .x = -8, .y = 8 },
    { .x = 8, .y = 8 },
};

/* Ten hit boxes after the table; nothing refers to them. */
const u32 sBaloreIntroUnusedBoxes[] = {
    HITBOX(-4, -32, 8, 32),
    HITBOX(-16, -32, 56, 24),
    HITBOX(-8, -32, 16, 24),
    HITBOX(0, -60, 16, 32),
    HITBOX(-12, -16, 24, 16),
    HITBOX(-16, -16, 32, 32),
    HITBOX(-8, -8, 16, 16),
    HITBOX(-6, -6, 12, 12),
    HITBOX(-8, -8, 16, 16),
    HITBOX(-20, -10, 20, 20),
};
