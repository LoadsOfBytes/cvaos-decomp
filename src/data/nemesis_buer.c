/*
 * Nemesis turn speeds and Buer death positions, generated from the ROM.
 */
#include "types.h"
#include "hitbox.h"
#include "data/enemy_data.h"

const u16 sNemesisTurn[3] = {
    0x320, 0xFE70, 0,
};

/* A hit box after the table; nothing refers to it. */
const u32 sNemesisUnusedBox[] = {
    HITBOX(-20, -20, 40, 40),
};

const s16 sBuerPositions[8][2] = {
    { 0x14, 0 },
    { 0xF, 0xF },
    { 0, 0x14 },
    { -0xF, 0xF },
    { -0x14, 0 },
    { -0xF, -0xF },
    { 0, -0x14 },
    { 0xF, -0xF },
};

const u32 sBuerUnusedBox[] = {
    HITBOX(-20, -20, 40, 40),
};
