/*
 * Walk profiles of the thrown red souls, Siren notes and the Une walk profile,
 * generated from the ROM.
 */
#include "types.h"
#include "data/player_data.h"

/* Walk profiles: sample count, top, bottom, half width, samples. */
const s16 sRedSoulThrowWalkProfile0[] = {
    1, -0x10, 0, 6, -8, 1, -8, 0, 3, -4,
};

const s16 sRedSoulThrowWalkProfile1[] = {
    1, -6, 6, 4, 0,
};

const u16 sSkillSirenNotes[] = {
    0xDD, 0xDE,
};

const u8 sSkillUneWalkProfile[] = {
    1, 0, 0xFC, 0xFF, 0, 0, 2, 0, 0xFE, 0xFF,
};
