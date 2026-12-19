/*
 * Ending centre effect offsets and Mina's conversation table, generated from the ROM.
 * scene_data.h is not included: it declares sEventSceneMinaTalkTable as struct
 * TalkTable, which is word-aligned, while the table sits at an odd address.
 */
#include "types.h"
#include "dr_objhit_strings.h"

const s32 sEventSceneEndingCenterEffectOffsets[] = {
    1, 2, 4, 4, 5, 5, 7,
    8, 9, 0xA, 0xB, 0xC, 0xD, 0xE,
    0xF, 0x10, 0x11, 0x12, 0x13, 0x14, 0x15,
};

DR_OBJHIT_STRINGS(sEndingCenterEffectUnusedText0);

DR_OBJHIT_STRINGS(sEndingCenterEffectUnusedText1);

/* struct TalkTable: 7 groups of 8 conversation numbers (EventSceneMinaTalk_PickConversation). */
const u8 sEventSceneMinaTalkTable[7][8] = {
    { 0, 9, 0, 1, 4, 0, 8, 3 },
    { 7, 3, 9, 4, 7, 8, 9, 1 },
    { 5, 9, 3, 5, 9, 4, 7, 8 },
    { 6, 4, 9, 8, 3, 1, 2, 7 },
    { 8, 2, 9, 1, 3, 4, 8, 7 },
    { 9, 1, 2, 3, 4, 2, 3, 4 },
    { 9, 9, 3, 9, 9, 4, 9, 8 },
};

DR_OBJHIT_STRINGS(sMinaTalkUnusedText);
