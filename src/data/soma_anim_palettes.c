/*
 * Soma: palette of each player animation and the dash animations of the
 * transformation forms, generated from the ROM.
 */
#include "types.h"
#include "data/graphics.h"
#include "data/player_data.h"

/* Palette offset of each player animation (0 = the normal palette). */
const u8 sSomaAnimPalettes[] = {
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 2, 2, 0, 0, 0, 0, 0, 0, 0, 3, 3, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0, 0,
    0, 0, 0, 0, 0, 0, 0, 0, 0, 4, 4, 5, 0, 0, 0, 0,
    0, 0, 0,
};

/* { start, dash, end } animation of each transformation form (sSomaDashFormAnims). */
const u8 sSomaDashFormAnim0[] = {
    0x21, 0x22, 0x23,
};

const u8 sSomaDashFormAnim1[] = {
    0x2B, 0x2A, 0x2C,
};

const u8 sSomaDashFormAnim2[] = {
    0x4C, 0x4B, 0x4D,
};
