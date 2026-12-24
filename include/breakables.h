#ifndef BREAKABLES_H
#define BREAKABLES_H

/* Functions of object/breakables.c used by other files. */

#include "types.h"
#include "structs/ewram.h"
#include "structs/main.h"

extern void BreakableBlockCreate(struct Entity *entity);
extern void BreakableBlockUpdate(struct Entity *entity);
extern void CrumblingWallCreate(struct Entity *entity);
extern void CrumblingWallUpdate(struct Entity *entity);
extern void BossFlagEnemySpawnerCreate(struct Entity *entity);
extern void BossFlagEnemySpawnerUpdate(struct Entity *entity);
extern void GameFlagEnemySpawnerCreate(struct Entity *entity);
extern void GameFlagEnemySpawnerUpdate(struct Entity *entity);
extern void TriggerZoneUpdate(struct Entity *entity);
extern void TriggerZoneCreate(struct Entity *entity);
extern void SwingingPlatformCreate(struct Entity *entity);
extern void SwingingPlatformUpdate(struct Entity *entity);
extern void BreakablePropCreate(struct Entity *entity);
extern void BreakablePropUpdate(struct Entity *entity);
extern void CandleCreate(struct Entity *entity);
extern void CandleUpdate(struct Entity *entity);

#endif /* BREAKABLES_H */
