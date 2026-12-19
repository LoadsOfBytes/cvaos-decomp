/*
 * Path of the spinning blade (object 19), generated from the ROM.
 * Struct fields that are zero are left out.
 */
#include "types.h"
#include "data/object_data.h"

const struct SpinningBladeStep sSpinningBladeSteps[4] = {
    { .velX = 0x10000 },
    { .time = 0x160000, .velY = 0x10000 },
    { .velX = -0x10000 },
    { .time = 0x160000, .velY = -0x10000 },
};
