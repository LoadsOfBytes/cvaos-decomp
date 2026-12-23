/*
 * sGoldDrops: generated from the ROM (struct fields that are zero are left
 * out).
 */
#include "types.h"
#include "data/engine_data.h"
#include "constants/text_ids.h"

const struct GoldDrop sGoldDrops[] = {
    [0] = {
        .amount = 1,
        .message = TEXT_GOLD_1,
        .palette = 6,
        .frame = 21,
        .animated = 1,
    },
    [1] = {
        .amount = 10,
        .message = TEXT_GOLD_10,
        .palette = 7,
        .frame = 21,
        .animated = 1,
    },
    [2] = {
        .amount = 50,
        .message = TEXT_GOLD_50,
        .palette = 9,
        .frame = 21,
        .animated = 1,
    },
    [3] = {
        .amount = 100,
        .message = TEXT_GOLD_100,
        .palette = 8,
        .frame = 21,
        .animated = 1,
    },
    [4] = {
        .amount = 500,
        .message = TEXT_GOLD_500,
        .palette = 6,
        .frame = 33,
    },
    [5] = {
        .amount = 1000,
        .message = TEXT_GOLD_1000,
        .palette = 7,
        .frame = 33,
    },
    [6] = {
        .amount = 2000,
        .message = TEXT_GOLD_2000,
        .palette = 8,
        .frame = 33,
    },
};
