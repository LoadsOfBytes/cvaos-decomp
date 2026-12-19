/*
 * Offsets of the Chaos mark parts, generated from the ROM.
 */
#include "types.h"
#include "dr_objhit_strings.h"
#include "data/enemy_data.h"

const struct HaloOffsets sChaosMarkOffsets = {
    .o = {
        { .y = -0x280000 },
        { .x = -0x100000, .y = -0x1A0000 },
        { .x = 0x100000, .y = -0x1A0000 },
    },
};

DR_OBJHIT_STRINGS(sChaosMarkUnusedText);
