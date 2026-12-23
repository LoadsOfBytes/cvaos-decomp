/*
 * sBreakablePropDrops, sBossRushRewards: generated from the ROM (struct fields
 * that are zero are left out).
 */
#include "types.h"
#include "data/object_data.h"
#include "constants/item_categories.h"
#include "constants/item_ids.h"
#include "constants/room_entities.h"

const u8 sBreakablePropDrops[][4] = {
    [PROP_DROP_SMALL_MANA] = { ITEM_CATEGORY_MANA, MANA_DROP_SMALL },
    [PROP_DROP_LARGE_MANA] = { ITEM_CATEGORY_MANA, MANA_DROP_LARGE },
    [PROP_DROP_GOLD_1] = { ITEM_CATEGORY_GOLD, GOLD_DROP_1 },
    [PROP_DROP_GOLD_10] = { ITEM_CATEGORY_GOLD, GOLD_DROP_10 },
    [PROP_DROP_GOLD_50] = { ITEM_CATEGORY_GOLD, GOLD_DROP_50 },
    [PROP_DROP_GOLD_100] = { ITEM_CATEGORY_GOLD, GOLD_DROP_100 },
    [PROP_DROP_GOLD_500] = { ITEM_CATEGORY_GOLD, GOLD_DROP_500 },
    [PROP_DROP_GOLD_1000] = { ITEM_CATEGORY_GOLD, GOLD_DROP_1000 },
};

const struct BossRushReward sBossRushRewards[] = {
    [0] = {
        .maxValue = 14400,
        .item = ITEM_ID_VALMANWAY + 1,
    },
    [1] = {
        .maxValue = 18000,
        .item = ITEM_ID_POSITRON_RIFLE + 1,
    },
    [2] = {
        .maxValue = 21600,
        .item = ITEM_ID_EXCALIBUR + 1,
    },
};
