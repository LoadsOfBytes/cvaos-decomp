/*
 * Minotaur axe frame lists by animation, from the ROM.
 */
#include "types.h"
#include "data/enemy_data.h"

const struct WeaponFrame *const sMinotaurAxeFrames[] = {
    sMinotaurAxeFrames0,
    sMinotaurAxeFrames0,
    sMinotaurAxeFrames1,
    sMinotaurAxeFrames2,
    sMinotaurAxeFrames3,
    NULL,
    NULL,
    NULL,
    NULL,
};

/* Twelve bytes after the table; nothing refers to them. */
const s16 sMinotaurAxeUnusedValues[] = {
    -0x30, -0x40, -0x2000, -1, -0x30, -0x10,
};
