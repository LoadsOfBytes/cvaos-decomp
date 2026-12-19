/*
 * Legion walking corpse spawner (spawnParam0 = point set), generated from the ROM: the
 * room positions (16.16) a corpse may appear at, and how many points each set has.
 */
#include "types.h"
#include "fixed_point.h"
#include "data/object_data.h"

const struct LegionWalkingCorpsePoint sLegionWalkingCorpseSpawnPoints0[] = {
    { Q16(192), Q16(176) },
    { Q16(320), Q16(176) },
    { Q16(672), Q16(176) },
    { Q16(736), Q16(176) },
    { Q16(800), Q16(176) },
    { Q16(864), Q16(176) },
};

const struct LegionWalkingCorpsePoint sLegionWalkingCorpseSpawnPoints1[] = {
    { Q16(160), Q16(176) },
    { Q16(288), Q16(176) },
    { Q16(704), Q16(176) },
    { Q16(832), Q16(176) },
};

const struct LegionWalkingCorpsePoint sLegionWalkingCorpseSpawnPoints2[] = {
    { Q16(-16), Q16(160) },
    { Q16(120), Q16(168) },
};

const struct LegionWalkingCorpsePoint sLegionWalkingCorpseSpawnPoints3[] = {
    { Q16(-16), Q16(416) },
    { Q16(120), Q16(424) },
};

const struct LegionWalkingCorpsePoint *const sLegionWalkingCorpsePoints[] = {
    sLegionWalkingCorpseSpawnPoints0,
    sLegionWalkingCorpseSpawnPoints1,
    sLegionWalkingCorpseSpawnPoints2,
    sLegionWalkingCorpseSpawnPoints3,
};

const u32 sLegionWalkingCorpsePointCounts[] = {
    6, 4, 2, 2,
};
