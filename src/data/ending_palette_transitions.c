/*
 * Palette transitions of the ending, generated from the ROM.
 */
#include "types.h"
#include "data/scene_data.h"
#include "data/graphics.h"

extern u8 sEventSceneEndingTransformationPalette[];

const struct PaletteTransition sEventSceneEndingPaletteTransitions[6] = {
    { .data = sEventSceneEndingTransformationPalette, .duration = 0x40 },
    {
        .data = sEventSceneEndingTransformationPalette,
        .count = 5,
        .duration = 0x10,
    },
    {
        .data = sEventSceneEndingTransformationPalette,
        .count = 6,
        .duration = 0x10,
    },
    {
        .data = sEventSceneEndingTransformationPalette,
        .count = 7,
        .duration = 0x10,
    },
    {
        .data = sEventSceneEndingTransformationPalette,
        .count = 8,
        .duration = 0x10,
    },
    {
        .data = sEventSceneEndingTransformationPalette,
        .count = 9,
        .duration = 0x10,
    },
};
