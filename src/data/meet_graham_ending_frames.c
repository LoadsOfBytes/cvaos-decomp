/*
 * Meet Graham animation list and the ending particle frames, generated from the ROM.
 */
#include "types.h"
#include "data/scene_data.h"

extern u8 sEventSceneEndingTransformationPalette[];

/* Animations of the Meet Graham scene, 0xFF ends the list (and padding). */
const u8 sEventSceneMeetGrahamAnimList[] = {
    0, 2, 3, 4, 0xFF, 0, 0, 0,
};

/* A copy of the list and a walk profile; nothing refers to them. */
const u8 sEventSceneMeetGrahamUnusedAnimList[] = {
    0, 2, 3, 4, 0xFF, 0, 0, 0,
};

const s16 sEventSceneMeetGrahamUnusedWalkProfile[] = {
    1, -0x1E, 0, 8, -0xF, 0,
};

const struct ParticleFrame sEventSceneEndingParticleFrameList[12] = {
    { .data = sEventSceneEndingTransformationPalette, .size = 1, .pad = 1 },
    { .data = sEventSceneEndingTransformationPalette, .size = 2, .pad = 1 },
    { .data = sEventSceneEndingTransformationPalette, .size = 3, .pad = 1 },
    { .data = sEventSceneEndingTransformationPalette, .size = 4, .pad = 1 },
    { .data = sEventSceneEndingTransformationPalette, .size = 3, .pad = 1 },
    { .data = sEventSceneEndingTransformationPalette, .size = 2, .pad = 1 },
    { .data = sEventSceneEndingTransformationPalette, .pad = 1 },
    { .data = sEventSceneEndingTransformationPalette, .size = 5, .pad = 1 },
    { .data = sEventSceneEndingTransformationPalette, .size = 6, .pad = 1 },
    { .data = sEventSceneEndingTransformationPalette, .size = 7, .pad = 1 },
    { .data = sEventSceneEndingTransformationPalette, .size = 8, .pad = 1 },
    { .data = sEventSceneEndingTransformationPalette, .size = 9, .pad = 1 },
};

const struct ParticleFrames sEventSceneEndingParticleFrames = {
    6, 1, sEventSceneEndingParticleFrameList,
};

/* A second set over the last six frames; nothing refers to it. */
const struct ParticleFrames sEventSceneEndingUnusedParticleFrames = {
    6, 0, &sEventSceneEndingParticleFrameList[6],
};
