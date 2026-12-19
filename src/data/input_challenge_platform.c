/*
 * Input challenge platform (object 0x35), generated from the ROM: the x position at
 * which each level stops, and the direction pattern of levels 1-5 ({count, keys}).
 */
#include "types.h"
#include "gba/keys.h"
#include "data/object_data.h"

const s16 sInputChallengePlatformLevelThresholds[] = {
    0x40, 0xC0, 0x160, 0x200, 0x2A0, 0x340,
};

const u8 sInputChallengePlatformLevel1Pattern[] = { 2, KEY_LEFT, KEY_RIGHT };
const u8 sInputChallengePlatformLevel2Pattern[] = { 2, KEY_UP, KEY_DOWN };
const u8 sInputChallengePlatformLevel3Pattern[] = { 3, KEY_RIGHT, KEY_DOWN, KEY_UP };
const u8 sInputChallengePlatformLevel4Pattern[] = { 3, KEY_UP, KEY_UP, KEY_DOWN };
const u8 sInputChallengePlatformLevel5Pattern[] = { 4, KEY_UP, KEY_RIGHT, KEY_DOWN, KEY_LEFT };

const u8 *const sInputChallengePlatformLevelPatterns[] = {
    sInputChallengePlatformLevel1Pattern,
    sInputChallengePlatformLevel2Pattern,
    sInputChallengePlatformLevel3Pattern,
    sInputChallengePlatformLevel4Pattern,
    sInputChallengePlatformLevel5Pattern,
};
