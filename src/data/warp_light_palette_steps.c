/*
 * Palette steps of the warp room side lights and the effect durations of the input
 * challenge platform, generated from the ROM.
 */
#include "types.h"
#include "data/object_data.h"

const struct WarpLightPaletteStep sWarpLightPaletteSteps[12] = {
    { .sourcePalette = 4 },
    { .sourcePalette = 7 },
    { .sourcePalette = 5 },
    { .sourcePalette = 6 },
    { .sourcePalette = 5 },
    { .sourcePalette = 7 },
    { .sourcePalette = 4 },
    { .sourcePalette = 7 },
    { .sourcePalette = 6 },
    { .sourcePalette = 5 },
    { .sourcePalette = 6 },
    { .sourcePalette = 7 },
};

/* Effect duration per input challenge level (InputChallengePlatform_UpdateState). */
const u8 sInputChallengePlatformEffectDurations[] = {
    0x3C, 0x36, 0x2E, 0x26, 0x1E,
};
