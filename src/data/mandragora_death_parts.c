/*
 * Mandragora death parts, generated from the ROM.
 */
#include "types.h"
#include "hitbox.h"
#include "data/enemy_data.h"

/* { x, y, frame, velocity x, velocity y, timer } of the five parts. */
const s8 sMandragoraDeathParts[5][6] = {
    { 0, 0, 0x1F, 0x10, 0x20, 0x28 },
    { 0, 0, 0x20, 0xA, 0x18, 0x1E },
    { 0, 0, 0x21, 8, 0x10, 0x1E },
    { 0, 0, 0x22, 4, 0x18, 0x30 },
    { 0, 0, 0x23, 0, 0x14, 0x30 },
};

/* A second set of parts and two hit boxes; nothing refers to them. */
const s8 sMandragoraUnusedDeathParts[5][6] = {
    { 0, 0, 0x1F, 0x20, 0x20, 0x28 },
    { 0, 0, 0x20, 0x1A, 0x28, 0x1E },
    { 0, 0, 0x21, 0x18, 0x20, 0x1E },
    { 0, 0, 0x22, 0x14, 0x28, 0x30 },
    { 0, 0, 0x23, 0x10, 0x20, 0x30 },
};

const u32 sMandragoraUnusedBoxes[] = {
    HITBOX(-16, -16, 32, 32),
    HITBOX(-127, -127, 255, 255),
};
