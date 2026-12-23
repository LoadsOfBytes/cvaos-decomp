/*
 * Background parallax sprites and palette cycles (object 0x07), generated from the ROM.
 * A palette cycle frame copies palette `sourcePalette` of a palette resource for
 * `duration` frames; struct BgPaletteCycle lists the frames of one cycle.
 */
#include "types.h"
#include "data/object_data.h"
#include "data/graphics.h"
#include "constants/bg_palette_cycles.h"

extern u8 sRoomPalette_0811A320[];
extern u8 sRoomPalette_0811AF08[];
extern u8 sRoomPalette_0811B06C[];
extern u8 sRoomPalette_0811B590[];
extern u8 sRoomPalette_0811BAB4[];
extern u8 sRoomPalette_0811BFD8[];
extern u8 sRoomPalette_0811C4FC[];
extern u8 sRoomPalette_0811CF88[];
extern u8 sRoomPalette_0811D4D0[];
extern u8 sRoomPalette_0811D5F4[];

/* Object 0x07 type 0: x, y, sprite frame and an unused byte of the four parallax sprites. */
const u8 sParallaxSpriteEntries[] = {
    16, 80, 11, 0,
    128, 88, 12, 0,
    48, 72, 13, 0,
    96, 56, 14, 0,
};

struct BgPaletteCycleFrame sBgPaletteCycle4Frames[] = {
    { sRoomPalette_0811A320, 36, 2 },
    { sRoomPalette_0811A320, 42, 2 },
};

struct BgPaletteCycleFrame sBgPaletteCycle0Frames[] = {
    { sRoomPalette_0811A320, 37, 2 },
    { sRoomPalette_0811A320, 38, 2 },
};

struct BgPaletteCycleFrame sBgPaletteCycle3Frames[] = {
    { sRoomPalette_0811A320, 5, 5 },
    { sRoomPalette_0811A320, 13, 5 },
    { sRoomPalette_0811A320, 14, 5 },
    { sRoomPalette_0811A320, 15, 5 },
};

struct BgPaletteCycleFrame sBgPaletteCycle5Frames[] = {
    { sRoomPalette_0811A320, 39, 3 },
    { sRoomPalette_0811A320, 43, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle25Frames[] = {
    { sRoomPalette_0811AF08, 0, 2 },
    { sRoomPalette_0811AF08, 10, 2 },
};

struct BgPaletteCycleFrame sBgPaletteCycle24Frames[] = {
    { sRoomPalette_0811B06C, 4, 3 },
    { sRoomPalette_0811B06C, 10, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle54Frames[] = {
    { sRoomPalette_0811B590, 32, 96 },
    { sRoomPalette_0811B590, 22, 4 },
    { sRoomPalette_0811B590, 32, 64 },
    { sRoomPalette_0811B590, 22, 4 },
    { sRoomPalette_0811B590, 32, 5 },
    { sRoomPalette_0811B590, 22, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle63Frames[] = {
    { sRoomPalette_0811B590, 20, 128 },
    { sRoomPalette_0811B590, 39, 4 },
    { sRoomPalette_0811B590, 20, 96 },
    { sRoomPalette_0811B590, 39, 4 },
    { sRoomPalette_0811B590, 20, 5 },
    { sRoomPalette_0811B590, 39, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle64Frames[] = {
    { sRoomPalette_0811B590, 21, 128 },
    { sRoomPalette_0811B590, 40, 4 },
    { sRoomPalette_0811B590, 21, 96 },
    { sRoomPalette_0811B590, 40, 4 },
    { sRoomPalette_0811B590, 21, 5 },
    { sRoomPalette_0811B590, 40, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle65Frames[] = {
    { sRoomPalette_0811B590, 17, 128 },
    { sRoomPalette_0811B590, 13, 4 },
    { sRoomPalette_0811B590, 17, 96 },
    { sRoomPalette_0811B590, 13, 4 },
    { sRoomPalette_0811B590, 17, 5 },
    { sRoomPalette_0811B590, 13, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle60Frames[] = {
    { sRoomPalette_0811B590, 21, 128 },
    { sRoomPalette_0811B590, 39, 4 },
    { sRoomPalette_0811B590, 21, 96 },
    { sRoomPalette_0811B590, 39, 4 },
    { sRoomPalette_0811B590, 21, 5 },
    { sRoomPalette_0811B590, 39, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle61Frames[] = {
    { sRoomPalette_0811B590, 20, 128 },
    { sRoomPalette_0811B590, 40, 4 },
    { sRoomPalette_0811B590, 20, 96 },
    { sRoomPalette_0811B590, 40, 4 },
    { sRoomPalette_0811B590, 20, 5 },
    { sRoomPalette_0811B590, 40, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle62Frames[] = {
    { sRoomPalette_0811B590, 9, 128 },
    { sRoomPalette_0811B590, 14, 4 },
    { sRoomPalette_0811B590, 9, 96 },
    { sRoomPalette_0811B590, 14, 4 },
    { sRoomPalette_0811B590, 9, 5 },
    { sRoomPalette_0811B590, 14, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle44Frames[] = {
    { sRoomPalette_0811B590, 33, 96 },
    { sRoomPalette_0811B590, 23, 4 },
    { sRoomPalette_0811B590, 33, 64 },
    { sRoomPalette_0811B590, 23, 4 },
    { sRoomPalette_0811B590, 33, 5 },
    { sRoomPalette_0811B590, 23, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle45Frames[] = {
    { sRoomPalette_0811B590, 34, 96 },
    { sRoomPalette_0811B590, 24, 4 },
    { sRoomPalette_0811B590, 34, 64 },
    { sRoomPalette_0811B590, 24, 4 },
    { sRoomPalette_0811B590, 34, 5 },
    { sRoomPalette_0811B590, 24, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle46Frames[] = {
    { sRoomPalette_0811B590, 35, 96 },
    { sRoomPalette_0811B590, 25, 4 },
    { sRoomPalette_0811B590, 35, 64 },
    { sRoomPalette_0811B590, 25, 4 },
    { sRoomPalette_0811B590, 35, 5 },
    { sRoomPalette_0811B590, 25, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle47Frames[] = {
    { sRoomPalette_0811B590, 36, 96 },
    { sRoomPalette_0811B590, 26, 4 },
    { sRoomPalette_0811B590, 36, 64 },
    { sRoomPalette_0811B590, 26, 4 },
    { sRoomPalette_0811B590, 36, 5 },
    { sRoomPalette_0811B590, 26, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle48Frames[] = {
    { sRoomPalette_0811B590, 37, 96 },
    { sRoomPalette_0811B590, 27, 4 },
    { sRoomPalette_0811B590, 37, 64 },
    { sRoomPalette_0811B590, 27, 4 },
    { sRoomPalette_0811B590, 37, 5 },
    { sRoomPalette_0811B590, 27, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle49Frames[] = {
    { sRoomPalette_0811B590, 38, 96 },
    { sRoomPalette_0811B590, 28, 4 },
    { sRoomPalette_0811B590, 38, 64 },
    { sRoomPalette_0811B590, 28, 4 },
    { sRoomPalette_0811B590, 38, 5 },
    { sRoomPalette_0811B590, 28, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle50Frames[] = {
    { sRoomPalette_0811B590, 32, 96 },
    { sRoomPalette_0811B590, 22, 4 },
    { sRoomPalette_0811B590, 32, 64 },
    { sRoomPalette_0811B590, 22, 4 },
    { sRoomPalette_0811B590, 32, 5 },
    { sRoomPalette_0811B590, 22, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle41Frames[] = {
    { sRoomPalette_0811B590, 0, 3 },
    { sRoomPalette_0811B590, 10, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle42Frames[] = {
    { sRoomPalette_0811B590, 5, 2 },
    { sRoomPalette_0811B590, 11, 2 },
    { sRoomPalette_0811B590, 12, 2 },
    { sRoomPalette_0811B590, 11, 2 },
};

struct BgPaletteCycleFrame sBgPaletteCycle43Frames[] = {
    { sRoomPalette_0811B590, 31, 3 },
    { sRoomPalette_0811B590, 30, 3 },
    { sRoomPalette_0811B590, 29, 3 },
    { sRoomPalette_0811B590, 8, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle33Frames[] = {
    { sRoomPalette_0811BAB4, 9, 4 },
    { sRoomPalette_0811BAB4, 10, 4 },
    { sRoomPalette_0811BAB4, 11, 4 },
    { sRoomPalette_0811BAB4, 12, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle34Frames[] = {
    { sRoomPalette_0811BFD8, 21, 3 },
    { sRoomPalette_0811BFD8, 27, 3 },
    { sRoomPalette_0811BFD8, 28, 3 },
    { sRoomPalette_0811BFD8, 29, 3 },
    { sRoomPalette_0811BFD8, 30, 3 },
    { sRoomPalette_0811BFD8, 31, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle35Frames[] = {
    { sRoomPalette_0811BFD8, 23, 5 },
    { sRoomPalette_0811BFD8, 12, 5 },
    { sRoomPalette_0811BFD8, 13, 5 },
    { sRoomPalette_0811BFD8, 14, 5 },
    { sRoomPalette_0811BFD8, 15, 5 },
    { sRoomPalette_0811BFD8, 26, 5 },
};

struct BgPaletteCycleFrame sBgPaletteCycle26Frames[] = {
    { sRoomPalette_0811BFD8, 3, 3 },
    { sRoomPalette_0811BFD8, 10, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle27Frames[] = {
    { sRoomPalette_0811BFD8, 6, 3 },
    { sRoomPalette_0811BFD8, 11, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle28Frames[] = {
    { sRoomPalette_0811BFD8, 21, 3 },
    { sRoomPalette_0811BFD8, 27, 3 },
    { sRoomPalette_0811BFD8, 28, 3 },
    { sRoomPalette_0811BFD8, 29, 3 },
    { sRoomPalette_0811BFD8, 30, 3 },
    { sRoomPalette_0811BFD8, 31, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle36Frames[] = {
    { sRoomPalette_0811BFD8, 20, 5 },
    { sRoomPalette_0811BFD8, 8, 5 },
    { sRoomPalette_0811BFD8, 9, 5 },
    { sRoomPalette_0811BFD8, 24, 5 },
};

struct BgPaletteCycleFrame sBgPaletteCycle38Frames[] = {
    { sRoomPalette_0811BFD8, 34, 3 },
    { sRoomPalette_0811BFD8, 35, 3 },
    { sRoomPalette_0811BFD8, 36, 3 },
    { sRoomPalette_0811BFD8, 37, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle39Frames[] = {
    { sRoomPalette_0811BFD8, 25, 3 },
    { sRoomPalette_0811BFD8, 38, 3 },
    { sRoomPalette_0811BFD8, 39, 3 },
    { sRoomPalette_0811BFD8, 40, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle40Frames[] = {
    { sRoomPalette_0811BFD8, 20, 8 },
    { sRoomPalette_0811BFD8, 8, 8 },
    { sRoomPalette_0811BFD8, 9, 8 },
    { sRoomPalette_0811BFD8, 24, 8 },
};

struct BgPaletteCycleFrame sBgPaletteCycle7Frames[] = {
    { sRoomPalette_0811C4FC, 3, 5 },
    { sRoomPalette_0811C4FC, 10, 5 },
    { sRoomPalette_0811C4FC, 11, 5 },
    { sRoomPalette_0811C4FC, 12, 5 },
};

struct BgPaletteCycleFrame sBgPaletteCycle8Frames[] = {
    { sRoomPalette_0811C4FC, 2, 5 },
    { sRoomPalette_0811C4FC, 13, 5 },
};

struct BgPaletteCycleFrame sBgPaletteCycle9Frames[] = {
    { sRoomPalette_0811C4FC, 3, 3 },
    { sRoomPalette_0811C4FC, 10, 3 },
    { sRoomPalette_0811C4FC, 11, 3 },
    { sRoomPalette_0811C4FC, 12, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle10Frames[] = {
    { sRoomPalette_0811C4FC, 16, 24 },
    { sRoomPalette_0811C4FC, 17, 20 },
    { sRoomPalette_0811C4FC, 18, 16 },
    { sRoomPalette_0811C4FC, 17, 20 },
};

struct BgPaletteCycleFrame sBgPaletteCycle11Frames[] = {
    { sRoomPalette_0811C4FC, 19, 2 },
    { sRoomPalette_0811C4FC, 20, 2 },
};

struct BgPaletteCycleFrame sBgPaletteCycle12Frames[] = {
    { sRoomPalette_0811C4FC, 3, 5 },
    { sRoomPalette_0811C4FC, 10, 5 },
    { sRoomPalette_0811C4FC, 11, 5 },
    { sRoomPalette_0811C4FC, 12, 5 },
};

struct BgPaletteCycleFrame sBgPaletteCycle14Frames[] = {
    { sRoomPalette_0811C4FC, 22, 3 },
    { sRoomPalette_0811C4FC, 23, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle23Frames[] = {
    { sRoomPalette_0811C4FC, 14, 3 },
    { sRoomPalette_0811C4FC, 15, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle15Frames[] = {
    { sRoomPalette_0811C4FC, 32, 3 },
    { sRoomPalette_0811C4FC, 33, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle16Frames[] = {
    { sRoomPalette_0811C4FC, 34, 3 },
    { sRoomPalette_0811C4FC, 35, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle17Frames[] = {
    { sRoomPalette_0811C4FC, 36, 3 },
    { sRoomPalette_0811C4FC, 37, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle18Frames[] = {
    { sRoomPalette_0811C4FC, 38, 3 },
    { sRoomPalette_0811C4FC, 39, 3 },
    { sRoomPalette_0811C4FC, 40, 3 },
    { sRoomPalette_0811C4FC, 41, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle19Frames[] = {
    { sRoomPalette_0811C4FC, 39, 3 },
    { sRoomPalette_0811C4FC, 40, 3 },
    { sRoomPalette_0811C4FC, 41, 3 },
    { sRoomPalette_0811C4FC, 38, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle20Frames[] = {
    { sRoomPalette_0811C4FC, 40, 3 },
    { sRoomPalette_0811C4FC, 41, 3 },
    { sRoomPalette_0811C4FC, 38, 3 },
    { sRoomPalette_0811C4FC, 39, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle21Frames[] = {
    { sRoomPalette_0811C4FC, 41, 3 },
    { sRoomPalette_0811C4FC, 38, 3 },
    { sRoomPalette_0811C4FC, 39, 3 },
    { sRoomPalette_0811C4FC, 40, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle13Frames[] = {
    { sConveyorSwitchBgPalette, 39, 5 },
    { sConveyorSwitchBgPalette, 28, 5 },
    { sConveyorSwitchBgPalette, 39, 5 },
    { sConveyorSwitchBgPalette, 28, 48 },
};

struct BgPaletteCycleFrame sBgPaletteCycle51Frames[] = {
    { sDebugBgDispTestBgPalette, 33, 3 },
    { sDebugBgDispTestBgPalette, 34, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle52Frames[] = {
    { sDebugBgDispTestBgPalette, 35, 3 },
    { sDebugBgDispTestBgPalette, 36, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle53Frames[] = {
    { sDebugBgDispTestBgPalette, 37, 3 },
    { sDebugBgDispTestBgPalette, 31, 3 },
};

struct BgPaletteCycleFrame sBgPaletteCycle29Frames[] = {
    { sRoomPalette_0811CF88, 20, 5 },
    { sRoomPalette_0811CF88, 32, 5 },
    { sRoomPalette_0811CF88, 33, 5 },
    { sRoomPalette_0811CF88, 34, 5 },
};

struct BgPaletteCycleFrame sBgPaletteCycle30Frames[] = {
    { sRoomPalette_0811CF88, 23, 4 },
    { sRoomPalette_0811CF88, 38, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle31Frames[] = {
    { sRoomPalette_0811CF88, 24, 24 },
    { sRoomPalette_0811CF88, 39, 20 },
    { sRoomPalette_0811CF88, 40, 16 },
    { sRoomPalette_0811CF88, 39, 20 },
};

struct BgPaletteCycleFrame sBgPaletteCycle32Frames[] = {
    { sRoomPalette_0811CF88, 21, 4 },
    { sRoomPalette_0811CF88, 35, 4 },
    { sRoomPalette_0811CF88, 36, 4 },
    { sRoomPalette_0811CF88, 37, 4 },
    { sRoomPalette_0811CF88, 36, 4 },
    { sRoomPalette_0811CF88, 35, 4 },
};

struct BgPaletteCycleFrame sBgPaletteCycle66Frames[] = {
    { sRoomPalette_0811D4D0, 1, 128 },
    { sRoomPalette_0811D4D0, 2, 5 },
    { sRoomPalette_0811D4D0, 3, 5 },
    { sRoomPalette_0811D4D0, 4, 5 },
    { sRoomPalette_0811D4D0, 5, 5 },
    { sRoomPalette_0811D4D0, 6, 6 },
    { sRoomPalette_0811D4D0, 7, 6 },
    { sRoomPalette_0811D4D0, 8, 6 },
};

struct BgPaletteCycleFrame sBgPaletteCycle55Frames[] = {
    { sEventSceneEndingTransformationPalette, 16, 2 },
    { sEventSceneEndingTransformationPalette, 21, 2 },
};

struct BgPaletteCycleFrame sBgPaletteCycle56Frames[] = {
    { sEventSceneEndingTransformationPalette, 17, 2 },
    { sEventSceneEndingTransformationPalette, 22, 2 },
};

struct BgPaletteCycleFrame sBgPaletteCycle57Frames[] = {
    { sEventSceneEndingTransformationPalette, 18, 2 },
    { sEventSceneEndingTransformationPalette, 23, 2 },
};

struct BgPaletteCycleFrame sBgPaletteCycle58Frames[] = {
    { sEventSceneEndingTransformationPalette, 19, 2 },
    { sEventSceneEndingTransformationPalette, 24, 2 },
};

struct BgPaletteCycleFrame sBgPaletteCycle59Frames[] = {
    { sEventSceneEndingTransformationPalette, 20, 2 },
    { sEventSceneEndingTransformationPalette, 25, 2 },
};

struct BgPaletteCycleFrame sBgPaletteCycle37Frames[] = {
    { sRoomPalette_0811D5F4, 1, 8 },
    { sRoomPalette_0811D5F4, 2, 10 },
    { sRoomPalette_0811D5F4, 3, 14 },
    { sRoomPalette_0811D5F4, 4, 24 },
    { sRoomPalette_0811D5F4, 3, 14 },
    { sRoomPalette_0811D5F4, 2, 10 },
};

struct BgPaletteCycle sBgPaletteCycles[] = {
    [BG_PALETTE_CYCLE_UNUSED_1] = { 2, 6, sBgPaletteCycle0Frames },
    [BG_PALETTE_CYCLE_CORRIDOR_1] = { 2, 6, sBgPaletteCycle0Frames },
    [BG_PALETTE_CYCLE_CORRIDOR_2] = { 2, 6, sBgPaletteCycle0Frames },
    [BG_PALETTE_CYCLE_CORRIDOR_3] = { 4, 5, sBgPaletteCycle3Frames },
    [BG_PALETTE_CYCLE_CORRIDOR_4] = { 2, 4, sBgPaletteCycle4Frames },
    [BG_PALETTE_CYCLE_CORRIDOR_5] = { 2, 7, sBgPaletteCycle5Frames },
    [BG_PALETTE_CYCLE_CORRIDOR_6] = { 2, 5, sBgPaletteCycle0Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_1] = { 4, 3, sBgPaletteCycle7Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_2] = { 2, 2, sBgPaletteCycle8Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_3] = { 4, 3, sBgPaletteCycle9Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_4] = { 4, 0, sBgPaletteCycle10Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_5] = { 2, 3, sBgPaletteCycle11Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_6] = { 4, 5, sBgPaletteCycle12Frames },
    [BG_PALETTE_CYCLE_ARENA] = { 4, 7, sBgPaletteCycle13Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_7] = { 2, 6, sBgPaletteCycle14Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_8] = { 2, 0, sBgPaletteCycle15Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_9] = { 2, 2, sBgPaletteCycle16Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_10] = { 2, 4, sBgPaletteCycle17Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_11] = { 4, 6, sBgPaletteCycle18Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_12] = { 4, 7, sBgPaletteCycle19Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_13] = { 4, 8, sBgPaletteCycle20Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_14] = { 4, 9, sBgPaletteCycle21Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_15] = { 2, 6, sBgPaletteCycle17Frames },
    [BG_PALETTE_CYCLE_RESERVOIR_16] = { 2, 3, sBgPaletteCycle23Frames },
    [BG_PALETTE_CYCLE_DANCE_HALL] = { 2, 4, sBgPaletteCycle24Frames },
    [BG_PALETTE_CYCLE_STUDY] = { 2, 0, sBgPaletteCycle25Frames },
    [BG_PALETTE_CYCLE_CLOCK_TOWER_1] = { 2, 3, sBgPaletteCycle26Frames },
    [BG_PALETTE_CYCLE_CLOCK_TOWER_2] = { 2, 6, sBgPaletteCycle27Frames },
    [BG_PALETTE_CYCLE_CLOCK_TOWER_3] = { 6, 5, sBgPaletteCycle28Frames },
    [BG_PALETTE_CYCLE_FORBIDDEN_1] = { 4, 4, sBgPaletteCycle29Frames },
    [BG_PALETTE_CYCLE_FORBIDDEN_2] = { 2, 7, sBgPaletteCycle30Frames },
    [BG_PALETTE_CYCLE_FORBIDDEN_3] = { 4, 8, sBgPaletteCycle31Frames },
    [BG_PALETTE_CYCLE_FORBIDDEN_4] = { 6, 5, sBgPaletteCycle32Frames },
    [BG_PALETTE_CYCLE_GARDEN] = { 4, 9, sBgPaletteCycle33Frames },
    [BG_PALETTE_CYCLE_CLOCK_TOWER_4] = { 6, 5, sBgPaletteCycle34Frames },
    [BG_PALETTE_CYCLE_CLOCK_TOWER_5] = { 6, 7, sBgPaletteCycle35Frames },
    [BG_PALETTE_CYCLE_CLOCK_TOWER_6] = { 4, 4, sBgPaletteCycle36Frames },
    [BG_PALETTE_CYCLE_CHAOS_ROOM] = { 6, 1, sBgPaletteCycle37Frames },
    [BG_PALETTE_CYCLE_CLOCK_TOWER_7] = { 4, 0, sBgPaletteCycle38Frames },
    [BG_PALETTE_CYCLE_CLOCK_TOWER_8] = { 4, 9, sBgPaletteCycle39Frames },
    [BG_PALETTE_CYCLE_CLOCK_TOWER_9] = { 4, 4, sBgPaletteCycle40Frames },
    [BG_PALETTE_CYCLE_QUARTERS_1] = { 2, 0, sBgPaletteCycle41Frames },
    [BG_PALETTE_CYCLE_QUARTERS_2] = { 4, 5, sBgPaletteCycle42Frames },
    [BG_PALETTE_CYCLE_QUARTERS_3] = { 4, 8, sBgPaletteCycle43Frames },
    [BG_PALETTE_CYCLE_QUARTERS_4] = { 6, 1, sBgPaletteCycle44Frames },
    [BG_PALETTE_CYCLE_QUARTERS_5] = { 6, 2, sBgPaletteCycle45Frames },
    [BG_PALETTE_CYCLE_QUARTERS_6] = { 6, 3, sBgPaletteCycle46Frames },
    [BG_PALETTE_CYCLE_QUARTERS_7] = { 6, 4, sBgPaletteCycle47Frames },
    [BG_PALETTE_CYCLE_QUARTERS_8] = { 6, 5, sBgPaletteCycle48Frames },
    [BG_PALETTE_CYCLE_QUARTERS_9] = { 6, 6, sBgPaletteCycle49Frames },
    [BG_PALETTE_CYCLE_QUARTERS_10] = { 6, 0, sBgPaletteCycle50Frames },
    [BG_PALETTE_CYCLE_TOP_FLOOR_1] = { 2, 1, sBgPaletteCycle51Frames },
    [BG_PALETTE_CYCLE_TOP_FLOOR_2] = { 2, 3, sBgPaletteCycle52Frames },
    [BG_PALETTE_CYCLE_TOP_FLOOR_3] = { 2, 5, sBgPaletteCycle53Frames },
    [BG_PALETTE_CYCLE_QUARTERS_11] = { 6, 0, sBgPaletteCycle54Frames },
    [BG_PALETTE_CYCLE_ENDING_ROOM_1] = { 2, 0, sBgPaletteCycle55Frames },
    [BG_PALETTE_CYCLE_ENDING_ROOM_2] = { 2, 1, sBgPaletteCycle56Frames },
    [BG_PALETTE_CYCLE_ENDING_ROOM_3] = { 2, 2, sBgPaletteCycle57Frames },
    [BG_PALETTE_CYCLE_ENDING_ROOM_4] = { 2, 3, sBgPaletteCycle58Frames },
    [BG_PALETTE_CYCLE_ENDING_ROOM_5] = { 2, 4, sBgPaletteCycle59Frames },
    [BG_PALETTE_CYCLE_QUARTERS_12] = { 6, 4, sBgPaletteCycle60Frames },
    [BG_PALETTE_CYCLE_QUARTERS_13] = { 6, 5, sBgPaletteCycle61Frames },
    [BG_PALETTE_CYCLE_QUARTERS_14] = { 6, 9, sBgPaletteCycle62Frames },
    [BG_PALETTE_CYCLE_QUARTERS_15] = { 6, 4, sBgPaletteCycle63Frames },
    [BG_PALETTE_CYCLE_QUARTERS_16] = { 6, 5, sBgPaletteCycle64Frames },
    [BG_PALETTE_CYCLE_QUARTERS_17] = { 6, 1, sBgPaletteCycle65Frames },
    [BG_PALETTE_CYCLE_REALM] = { 8, 1, sBgPaletteCycle66Frames },
    [BG_PALETTE_CYCLE_UNUSED_2] = { 4, 2, sBgPaletteCycle38Frames },
};
